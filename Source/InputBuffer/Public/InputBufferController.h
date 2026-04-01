// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActionAndFunction.h"
#include "InputMappingContext.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputBufferController.generated.h"

/**
 * 
 */


USTRUCT(Blueprintable)
struct FBufferedAction
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InputBuffer")
	TObjectPtr<UInputAction> Action;
	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InputBuffer")
	float Timestamp;

	FBufferedAction()
	{
		Action = (nullptr);
		Timestamp = 0.f;
	}

	FBufferedAction(UInputAction* InAction, float InTimestamp):Action(InAction), Timestamp(InTimestamp){}
	
};

USTRUCT(Blueprintable)
struct FMappingInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InputBuffer")
	bool InitByDefault = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InputBuffer")
	int Priority = 0;
	
};

UCLASS(Blueprintable)
class INPUTBUFFER_API AInputBufferController : public APlayerController
{
	GENERATED_BODY()

public:
	
	// VARIABLES
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "InputBuffer")
	TMap<UInputMappingContext*, FMappingInfo> InputMappings;
	

	virtual void BeginPlay() override;

	
	//FUNCTIONS

	UFUNCTION()
	void EvaluateInputBuffer();

	UFUNCTION(BlueprintCallable, Category = "InputBuffer")
	void RemoveIMC(UInputMappingContext* IMC);

	UFUNCTION(BlueprintCallable, Category = "InputBuffer")
	void AddIMC(UInputMappingContext* IMC);
	
	UFUNCTION()
	void ClearActionfromBuffer(UInputAction* InAction);

	// FUNCTIONS
	AInputBufferController();
	
	UFUNCTION()
	virtual void SetupInputComponent() override;

	UFUNCTION()
	void ExecuteBufferedAction();

	UFUNCTION()
	void AddActionToBuffer(UInputAction* InAction);
	UFUNCTION()
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION()
	void ConsolidateBuffer();


	// VARIABLES
	
	UPROPERTY(BlueprintReadOnly, Category = "InputBuffer")
	TArray<TObjectPtr<UActionAndFunction>> BufferableActions;

	UPROPERTY(EditDefaultsOnly, Category = "InputBuffer")
	TArray<TSubclassOf<UActionAndFunction>> BufferableClasses;

	UPROPERTY()
	TMap<TObjectPtr<UInputAction>, TSubclassOf<UActionAndFunction>> InputActionAtlas;
	
	UPROPERTY()
	TArray<FBufferedAction> InputBuffer;

	UPROPERTY()
	bool bHasExecutedThisFrame = false;

	
	
};
