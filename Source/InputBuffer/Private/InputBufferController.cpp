// Copyright 2026 Andre Hanna. All Rights Reserved.

#include "InputBufferController.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputMappingContext.h"

AInputBufferController::AInputBufferController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AInputBufferController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComp = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EnhancedInputComp)
	{
		return;
	}

	for (const auto& ActionClass : BufferableClasses)
	{
		UActionAndFunction* Action = NewObject<UActionAndFunction>(this, ActionClass);
		BufferableActions.Add(Action);
	}

	if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player))
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			for (const auto& Mapping : InputMappings)
			{
				if (Mapping.Value.InitByDefault && Mapping.Key)
				{
					InputSystem->AddMappingContext(Mapping.Key, Mapping.Value.Priority);
				}
			}
		}
	}

	for (UActionAndFunction* BufferableAction : BufferableActions)
	{
		EnhancedInputComp->BindActionValueLambda(BufferableAction->Action, ETriggerEvent::Triggered, [this, BufferableAction](const FInputActionValue&)
		{
			AddActionToBuffer(BufferableAction->Action);
		});
	}
}

void AInputBufferController::AddActionToBuffer(UInputAction* InAction)
{
	InputBuffer.Emplace(InAction, GetWorld()->GetTimeSeconds());

	for (UActionAndFunction* BufferableAction : BufferableActions)
	{
		if (BufferableAction && BufferableAction->Action == InAction)
		{
			BufferableAction->OnBuffered();
			break;
		}
	}
}

// Executes the first valid buffered action in priority order (index 0 = highest priority).
// Only one action fires per frame; callers should not rely on clearing the full buffer in one tick.
void AInputBufferController::ExecuteBufferedAction()
{
	for (UActionAndFunction* BufferableAction : BufferableActions)
	{
		const int32 Index = InputBuffer.IndexOfByPredicate([&BufferableAction](const FBufferedAction& Action)
		{
			return (Action.Action == BufferableAction->Action) && BufferableAction->CanExecute();
		});

		if (Index != INDEX_NONE)
		{
			BufferableAction->Execute();
			InputBuffer.RemoveAt(Index);
			return;
		}
	}
}

void AInputBufferController::EvaluateInputBuffer()
{
	ConsolidateBuffer();

	if (!InputBuffer.IsEmpty())
	{
		ExecuteBufferedAction();
	}
}

void AInputBufferController::RemoveIMC(UInputMappingContext* IMC)
{
	if (!IMC) return;

	ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player);
	if (!LocalPlayer) return;

	UEnhancedInputLocalPlayerSubsystem* InputSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!InputSystem) return;

	InputSystem->RemoveMappingContext(IMC);
}

void AInputBufferController::AddIMC(UInputMappingContext* IMC)
{
	if (!IMC) return;

	ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player);
	if (!LocalPlayer) return;

	UEnhancedInputLocalPlayerSubsystem* InputSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!InputSystem) return;

	const FMappingInfo* Info = InputMappings.Find(IMC);
	InputSystem->AddMappingContext(IMC, Info ? Info->Priority : 0);
}

void AInputBufferController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	EvaluateInputBuffer();
}

void AInputBufferController::ConsolidateBuffer()
{
	const float CurrentTime = GetWorld()->GetTimeSeconds();

	for (int32 i = InputBuffer.Num() - 1; i >= 0; i--)
	{
		const FBufferedAction& BufferedAction = InputBuffer[i];

		const TObjectPtr<UActionAndFunction>* FoundPtr = BufferableActions.FindByPredicate(
			[&BufferedAction](const TObjectPtr<UActionAndFunction>& Instance)
			{
				return Instance && Instance->Action == BufferedAction.Action;
			});

		if (!FoundPtr)
		{
			continue;
		}

		if (CurrentTime - BufferedAction.Timestamp > FoundPtr->Get()->BufferWindow)
		{
			InputBuffer.RemoveAt(i);
		}
	}
}

void AInputBufferController::ClearActionFromBuffer(UInputAction* InAction)
{
	InputBuffer.RemoveAll([InAction](const FBufferedAction& A) { return A.Action == InAction; });
}
