// Copyright 2026 Andre Hanna. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "InputAction.h"
#include "ActionAndFunction.generated.h"

UCLASS(Blueprintable)
class INPUTBUFFER_API UActionAndFunction : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "InputBuffer")
	TObjectPtr<UInputAction> Action;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "InputBuffer")
	float BufferWindow;

	UFUNCTION(BlueprintNativeEvent)
	bool CanExecute();
	virtual bool CanExecute_Implementation();

	UFUNCTION(BlueprintNativeEvent)
	void OnBuffered();
	virtual void OnBuffered_Implementation();

	UFUNCTION(BlueprintNativeEvent)
	void Execute();
	virtual void Execute_Implementation();

	UFUNCTION(BlueprintNativeEvent)
	void AnyButtonPressed();
	virtual void AnyButtonPressed_Implementation();

	virtual UWorld* GetWorld() const override;
};
