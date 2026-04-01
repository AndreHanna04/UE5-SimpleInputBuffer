// Fill out your copyright notice in the Description page of Project Settings.


#include "InputBufferController.h"

AInputBufferController::AInputBufferController()
{
	PrimaryActorTick.bCanEverTick = true;
	
}

void AInputBufferController::BeginPlay()
{
	Super::BeginPlay();
}


void AInputBufferController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UEnhancedInputComponent* EnhancedInputComp = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EnhancedInputComp)
	{
		return;
	}
	
	for (auto Classes : BufferableClasses)
	{
			UActionAndFunction* Action =  NewObject<UActionAndFunction>(this, Classes);
			BufferableActions.Add(Action);
			InputActionAtlas.Add(Classes.GetDefaultObject()->Action, Classes);
	
	}
	
	if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player))
	{
		
		if (UEnhancedInputLocalPlayerSubsystem* InputSystem = (LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()))
		{
			for (auto Mapping : InputMappings)
			{
				if (Mapping.Value.InitByDefault && Mapping.Key)
				{
					InputSystem->AddMappingContext(Mapping.Key, Mapping.Value.Priority);
				};
			}
		};
	}
	
		for (UActionAndFunction* BufferableAction : BufferableActions)
		{
			EnhancedInputComp->BindActionValueLambda(BufferableAction->Action, ETriggerEvent::Triggered, [this, BufferableAction](const FInputActionValue& InputActionValue)
			{
				AddActionToBuffer(BufferableAction->Action);
			});
			
			
		
		}
	
}


void AInputBufferController::AddActionToBuffer(UInputAction* InAction)
{
	
	InputBuffer.Emplace(InAction, GetWorld()->GetTimeSeconds());
	
}

// This buffer evaluates the oldest input with highest priority. Can be switched to a fixed size buffer if you want to do latest input as highest priority
void AInputBufferController::ExecuteBufferedAction()
{
	
		for (UActionAndFunction* BufferableAction : BufferableActions )
		{
			int Index = InputBuffer.IndexOfByPredicate([&BufferableAction](const FBufferedAction& Action)
			{
				return (Action.Action == BufferableAction->Action) && BufferableAction->CanExecute();
			});

			if (Index != INDEX_NONE)
			{
				BufferableAction->Execute();
				InputBuffer.RemoveAt(Index);
				bHasExecutedThisFrame = true;
				return;
			}
				
		} 
}


	void AInputBufferController::EvaluateInputBuffer()
	{
		ConsolidateBuffer();

		if (!InputBuffer.IsEmpty())
			ExecuteBufferedAction();
	}

void AInputBufferController::RemoveIMC(UInputMappingContext* IMC)
{
	ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player);
	UEnhancedInputLocalPlayerSubsystem* InputSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();

	InputSystem->RemoveMappingContext(IMC);
	
}

void AInputBufferController::AddIMC(UInputMappingContext* IMC)
{
	ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player);
	UEnhancedInputLocalPlayerSubsystem* InputSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();

	InputSystem->AddMappingContext(IMC, 1);
}


void AInputBufferController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	EvaluateInputBuffer();
}

void AInputBufferController::ConsolidateBuffer()
{
	const float CurrentTime = GetWorld()->GetTimeSeconds();
	
	if (!InputBuffer.IsEmpty())
	{
		for (int i = InputBuffer.Num() - 1; i>= 0; i-- )
		{
			const FBufferedAction& BufferedAction = InputBuffer[i];
			
			TObjectPtr<UActionAndFunction>* FoundPtr = BufferableActions.FindByPredicate([&BufferedAction](const UActionAndFunction* Instance)
			{
				return Instance->Action == BufferedAction.Action;
			});
			if (!FoundPtr)
			{
				continue;
			}
			UActionAndFunction* ActionInst = FoundPtr->Get();
			if ((CurrentTime) - BufferedAction.Timestamp > ActionInst->BufferWindow)
			{
				InputBuffer.RemoveAt(i);
			}
			
			
		}
	}
};

void AInputBufferController::ClearActionfromBuffer(UInputAction* InAction)
{
	for (auto Action : InputBuffer)
	{
		if (Action.Action == InAction)
		{
		
		}
	}

}