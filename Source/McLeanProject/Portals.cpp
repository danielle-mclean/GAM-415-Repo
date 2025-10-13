// Fill out your copyright notice in the Description page of Project Settings.


#include "Portals.h"
#include "McLeanProjectCharacter.h" // Module 5
#include "Kismet/GameplayStatics.h" // Module 5

// Sets default values
APortals::APortals()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Module 5 x7
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	boxComp = CreateDefaultSubobject<UBoxComponent>("Box Comp");
	sceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>("Capture");
	rootArrow = CreateDefaultSubobject<UArrowComponent>("Root Arrow");

	RootComponent = boxComp;
	mesh->SetupAttachment(boxComp);
	sceneCapture->SetupAttachment(mesh);
	rootArrow->SetupAttachment(RootComponent);

	mesh->SetCollisionResponseToAllChannels(ECR_Ignore);
}

// Called when the game starts or when spawned
void APortals::BeginPlay()
{
	Super::BeginPlay();
	
	// Module 5 x2
	boxComp->OnComponentBeginOverlap.AddDynamic(this, &APortals::OnOverlapBegin);
	//mesh->SetHiddenInSceneCapture(true);
	//mesh->bCastStaticShadow(false);

	// Module 5
	if (mat) {
		mesh->SetMaterial(0, mat);
	}
}

// Called every frame
void APortals::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdatePortals(); // Module 5
}

// Module 5
void APortals::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AMcLeanProjectCharacter* playerChar = Cast<AMcLeanProjectCharacter>(OtherActor);

	if (playerChar) {
		if (OtherPortal) {
			if (!playerChar->isTeleporting) {
				playerChar->isTeleporting = true;
				FVector loc = OtherPortal->rootArrow->GetComponentLocation();
				playerChar->SetActorLocation(loc);

				FTimerHandle TimerHandle;
				FTimerDelegate TimerDelegate;
				TimerDelegate.BindUFunction(this, "SetBool", playerChar);
				GetWorld()->GetTimerManager().SetTimer(TimerHandle, TimerDelegate, 1, false);
			}
		}
	}
}

// Module 5
void APortals::SetBool(AMcLeanProjectCharacter* playerChar)
{
	if (playerChar) {
		playerChar->isTeleporting = false;
	}
}

// Module 5
void APortals::UpdatePortals() 
{
	FVector Location = this->GetActorLocation() - OtherPortal->GetActorLocation();
	FVector camLocation = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->GetTransformComponent()->GetComponentLocation();
	FRotator camRotation = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->GetTransformComponent()->GetComponentRotation();
	FVector CombinedLocation = camLocation + Location;

	sceneCapture->SetWorldLocationAndRotation(CombinedLocation, camRotation);
}
