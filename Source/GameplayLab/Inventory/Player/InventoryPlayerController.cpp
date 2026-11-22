// Fill out your copyright notice in the Description page of Project Settings.

#include "InventoryPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Inventory/InventoryComponent.h"
#include "Core/UI/GLUITags.h"
#include "Core/UI/Framework/GLUIManagerSubsystem.h"
#include "Inventory/UI/InventoryUIFeature.h"

AInventoryPlayerController::AInventoryPlayerController()
{
	bReplicateUsingRegisteredSubObjectList = true;

	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
}

void AInventoryPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	const ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (!LocalPlayer)
	{
		return;
	}
	
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (InputSubsystem && InputMappingContext)
	{
		InputSubsystem->AddMappingContext(InputMappingContext, 0);
	}
	
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);
	
	EnhancedInputComponent->BindAction(InventoryAction, ETriggerEvent::Completed, this, &ThisClass::ToggleInventory);
}

void AInventoryPlayerController::ToggleInventory()
{
	if (const UGLUIManagerSubsystem* UIManagerSubsystem = GetGameInstance()->GetSubsystem<UGLUIManagerSubsystem>())
	{
		if (UInventoryUIFeature* Feature = UIManagerSubsystem->GetOrCreateUIFeature<UInventoryUIFeature>(GLGameplayTags::UI_Feature_Inventory))
		{
			Feature->ToggleInventory();
		}
	}
}

UInventoryComponent* AInventoryPlayerController::GetInventoryComponent() const
{
	return InventoryComponent;
}
