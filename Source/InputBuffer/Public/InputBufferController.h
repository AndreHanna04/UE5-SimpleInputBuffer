// Copyright 2026 Andre Hanna. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ActionAndFunction.h"
#include "GameFramework/PlayerController.h"
#include "InputBufferController.generated.h"

class UInputMappingContext;

USTRUCT(BlueprintType)
struct FBufferedAction
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InputBuffer")
	TObjectPtr<UInputAction> Action;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InputBuffer")
	float Timestamp;

	FBufferedAction() : Action(nullptr), Timestamp(0.f) {}
	FBufferedAction(UInputAction* InAction, float InTimestamp) : Action(InAction), Timestamp(InTimestamp) {}
};

USTRUCT(BlueprintType)
struct FMappingInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InputBuffer")
	bool InitByDefault = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InputBuffer")
	int32 Priority = 0;
};

UCLASS(Blueprintable)
class INPUTBUFFER_API AInputBufferController : public APlayerController
{
	GENERATED_BODY()

public:
	AInputBufferController();

	// Config — assigned in editor per controller Blueprint
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "InputBuffer")
	TMap<UInputMappingContext*, FMappingInfo> InputMappings;

	UPROPERTY(EditDefaultsOnly, Category = "InputBuffer")
	TArray<TSubclassOf<UActionAndFunction>> BufferableClasses;

	// Runtime — ordered by execution priority (index 0 = highest)
	UPROPERTY(BlueprintReadOnly, Category = "InputBuffer")
	TArray<TObjectPtr<UActionAndFunction>> BufferableActions;

	UFUNCTION(BlueprintCallable, Category = "InputBuffer")
	void RemoveIMC(UInputMappingContext* IMC);

	// Adds an IMC using its registered priority in InputMappings, or 0 if not registered.
	UFUNCTION(BlueprintCallable, Category = "InputBuffer")
	void AddIMC(UInputMappingContext* IMC);

	UFUNCTION(BlueprintCallable, Category = "InputBuffer")
	void ClearActionFromBuffer(UInputAction* InAction);

protected:
	virtual void SetupInputComponent() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	UPROPERTY()
	TArray<FBufferedAction> InputBuffer;

	void EvaluateInputBuffer();
	void ExecuteBufferedAction();
	void AddActionToBuffer(UInputAction* InAction);
	void ConsolidateBuffer();
};
