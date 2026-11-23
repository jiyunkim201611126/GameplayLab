// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Vision2DPlayerController.generated.h"

class UInputAction;
class UInputMappingContext;
class ATopDownCameraActor;

UCLASS(Abstract)
class GAMEPLAYLAB_API AVision2DPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AVision2DPlayerController();
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
protected:
	virtual void BeginPlay() override;
	
	virtual void SetupInputComponent() override;
	
private:
	/**
	 * 카메라 액터를 생성하고 이 Controller의 ViewTarget으로 설정합니다.
	 * 로컬 PlayerController에서만 실행하며, 이미 카메라가 생성된 경우 아무 작업도 하지 않습니다.
	 */
	void InitializeCamera();
	
	void InitializeInputMapping() const;
	
	void MoveToCursor();
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	TSubclassOf<ATopDownCameraActor> CameraActorClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> InputMappingContext;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveToCursorAction;
	
private:
	UPROPERTY(Transient)
	TObjectPtr<ATopDownCameraActor> CameraActor;
};
