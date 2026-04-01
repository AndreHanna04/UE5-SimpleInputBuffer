// Fill out your copyright notice in the Description page of Project Settings.


#include "ActionAndFunction.h"




void UActionAndFunction::OnBuffered_Implementation()
{
	//Any process needed when the action is buffered.
}


bool UActionAndFunction::CanExecute_Implementation()
{
	//The requirements needed for an action to actually trigger
	return true;
}

void UActionAndFunction::Execute_Implementation()
{
	// The logic that an actual function should execute
	AnyButtonPressed();
}

void UActionAndFunction::AnyButtonPressed_Implementation()
{
}

UWorld* UActionAndFunction::GetWorld() const
{
	return GetOuter() ? GetOuter()->GetWorld() : nullptr;
}
