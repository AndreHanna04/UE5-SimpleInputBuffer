// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "EnhancedInput/Public/InputAction.h"
#include "ActionAndFunction.generated.h"
/**
 * 
 */
UCLASS(Blueprintable)
class INPUTBUFFER_API UActionAndFunction : public UObject
{

	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Category = "InputBuffer")
	UInputAction* Action;
	
	int Priority = 1;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "InputBuffer")
	float BufferWindow;
	
	UFUNCTION(BlueprintNativeEvent)
	bool CanExecute();
	
	//virtual bool CanExecute_Implementation();

	UFUNCTION( BlueprintNativeEvent)
	void OnBuffered();

	virtual void OnBuffered_Implementation();

	UFUNCTION( BlueprintNativeEvent)
	void Execute();

	virtual void Execute_Implementation();

	UFUNCTION( BlueprintNativeEvent)
	void AnyButtonPressed();
	
	
	virtual UWorld* GetWorld() const override;
};
