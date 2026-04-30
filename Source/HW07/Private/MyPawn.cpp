// Fill out your copyright notice in the Description page of Project Settings.


#include "MyPawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"



// Sets default values
AMyPawn::AMyPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("capsule"));
	SetRootComponent(Capsule);

	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("skeletalmesh"));
	SkeletalMeshComp->SetupAttachment(Capsule);
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> FindMesh(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny.SKM_Manny"));
	if (FindMesh.Succeeded() == true)
	{
		SkeletalMeshComp->SetSkeletalMeshAsset(FindMesh.Object);
	}
	SkeletalMeshComp->SetRelativeLocation(FVector(0.0f, 0.f, -90.f));
	SkeletalMeshComp->SetRelativeRotation(FRotator(0.0f, -90.f, 0.f));

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("springarm"));
	SpringArm->SetupAttachment(Capsule);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("camera"));
	Camera->SetupAttachment(SpringArm);

	Capsule->SetSimulatePhysics(false);
	Capsule->SetCollisionProfileName(TEXT("OverlapALL"));
	
	//float DeltaTime = GetWorld()->GetDeltaSeconds();
}

void AMyPawn::Move(const FInputActionValue& InValue)
{
	FVector2D MoveInput = InValue.Get<FVector2D>();

	float Deltatime = GetWorld()->GetDeltaSeconds();

	AddActorLocalOffset(FVector(MoveInput.X*MoveSpeed*Deltatime, MoveInput.Y*MoveSpeed*Deltatime, 0.f));
	
}

void AMyPawn::Look(const FInputActionValue& InValue)
{
	FVector2D LookInput = InValue.Get<FVector2D>();

	float Deltatime = GetWorld()->GetDeltaSeconds();

	AddActorLocalRotation(FRotator(0.f, LookInput.X*LookSpeed*Deltatime, 0.f));

	FRotator currentSpringArm = SpringArm->GetRelativeRotation();
	currentSpringArm += FRotator(-LookInput.Y*LookSpeed*Deltatime, 0.f, 0.f);
	SpringArm->SetRelativeRotation(currentSpringArm);
}

// Called when the game starts or when spawned
void AMyPawn::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetController<APlayerController>();
	if (IsValid(PC) == true)
	{
		if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* SubSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				if (IMC)
				{
					SubSystem->AddMappingContext(IMC, 0);
				}
			}
		}
	}
	
}

// Called every frame
void AMyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInput->BindAction(IAMove, ETriggerEvent::Triggered, this, &ThisClass::Move);
		EnhancedInput->BindAction(IALook, ETriggerEvent::Triggered, this, &ThisClass::Look);
	}
}

