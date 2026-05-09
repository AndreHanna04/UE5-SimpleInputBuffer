// Copyright 2026 Andre Hanna. All Rights Reserved.

#include "ActionAndFunction.h"

bool UActionAndFunction::CanExecute_Implementation()
{
	return true;
}

void UActionAndFunction::OnBuffered_Implementation()
{
}

void UActionAndFunction::Execute_Implementation()
{
	AnyButtonPressed();
}

void UActionAndFunction::AnyButtonPressed_Implementation()
{
}

UWorld* UActionAndFunction::GetWorld() const
{
	return GetOuter() ? GetOuter()->GetWorld() : nullptr;
}
