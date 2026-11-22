// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "InventoryGameMode.generated.h"

class ADroppedItem;
class AInventoryCharacter;

UCLASS()
class GAMEPLAYLAB_API AInventoryGameMode : public AGameMode
{
	GENERATED_BODY()
	
public:
	AInventoryGameMode();

	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;
	
	/** 월드에 랜덤한 드랍 아이템을 스폰하는 테스트용 함수입니다. */
	void SpawnRandomItem() const;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "CharacterClass")
	TSubclassOf<AInventoryCharacter> WarriorCharacter;
	
	UPROPERTY(EditDefaultsOnly, Category = "CharacterClass")
	TSubclassOf<AInventoryCharacter> WizardCharacter;
	
	UPROPERTY(EditDefaultsOnly, Category = "DroppedItem")
	TSubclassOf<ADroppedItem> DroppedItemClass;
};
