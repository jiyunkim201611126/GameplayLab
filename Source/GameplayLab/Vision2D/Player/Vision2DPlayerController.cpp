// Fill out your copyright notice in the Description page of Project Settings.

#include "Vision2DPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "Vision2D/Camera/TopDownCameraActor.h"

AVision2DPlayerController::AVision2DPlayerController()
{
	// Pawn을 Possess할 때 자동으로 ViewTarget을 전환하지 않도록 비활성화합니다.
	bAutoManageActiveCameraTarget = false;
	
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	DefaultMouseCursor = EMouseCursor::Default;
}

void AVision2DPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (!IsLocalController())
	{
		return;
	}
	
	InitializeCamera();
	InitializeInputMapping();
}

void AVision2DPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (CameraActor)
	{
		CameraActor->Destroy();
		CameraActor = nullptr;
	}
	
	Super::EndPlay(EndPlayReason);
}

void AVision2DPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EnhancedInputComponent || !MoveToCursorAction)
	{
		return;
	}
	
	EnhancedInputComponent->BindAction(
		MoveToCursorAction,
		ETriggerEvent::Triggered,
		this,
		&ThisClass::MoveToCursor);
}

void AVision2DPlayerController::InitializeCamera()
{
	if (CameraActor || !CameraActorClass)
	{
		return;
	}
	
	// 최초 카메라 중심은 Possess 중인 캐릭터 위치로 설정합니다.
	// 그 이후로는 독립적으로 이동합니다.
	FVector CameraSpawnLocation = FVector::ZeroVector;
	
	if (const APawn* ControlledPawn = GetPawn())
	{
		CameraSpawnLocation = ControlledPawn->GetActorLocation();
	}
	
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.Owner = this;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	
	CameraActor = GetWorld()->SpawnActor<ATopDownCameraActor>(
		CameraActorClass,
		CameraSpawnLocation,
		FRotator::ZeroRotator,
		SpawnParameters);
	
	if (!CameraActor)
	{
		return;
	}
	
	// 캐릭터 대신 독립 카메라 액터의 화면을 사용합니다.
	SetViewTarget(CameraActor);
}

void AVision2DPlayerController::InitializeInputMapping() const
{
	const ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (!LocalPlayer || !InputMappingContext)
	{
		return;
	}
	
	if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
	{
		InputSubsystem->AddMappingContext(InputMappingContext, 0);
	}
}

void AVision2DPlayerController::MoveToCursor()
{
	FHitResult CursorHit;
	
	const bool bHit = GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);
	if (!bHit || !CursorHit.bBlockingHit)
	{
		return;
	}
	
	UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, CursorHit.ImpactPoint);
}
