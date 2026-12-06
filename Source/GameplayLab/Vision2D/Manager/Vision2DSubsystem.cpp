// Fill out your copyright notice in the Description page of Project Settings.

#include "Vision2DSubsystem.h"

#include "Vision2D/Vision/Vision2DSourceComponent.h"

void UVision2DSubsystem::Register(UVision2DSourceComponent* Source)
{
	if (!Source || Source->GetWorld() != GetWorld())
	{
		return;
	}
	
	Sources.AddUnique(Source);
}

void UVision2DSubsystem::Unregister(UVision2DSourceComponent* Source)
{
	Sources.RemoveSingleSwap(Source);
}
