// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h" // Module 2
#include "NiagaraFunctionLibrary.h" // Module 3
#include "NiagaraComponent.h" // Module 3
#include "CubeDMIMod.generated.h"


class UNiagaraSystem; // Module 3

UCLASS()
class MCLEANPROJECT_API ACubeDMIMod : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACubeDMIMod();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


	// Module 2 (x4)
	// Uproperties to create box component, cube mesh, base material, and dynamic material instance
	UPROPERTY(EditAnywhere)
		UBoxComponent* boxComp;

	UPROPERTY(EditAnywhere)
		UStaticMeshComponent* cubeMesh;

	UPROPERTY(EditAnywhere)
		UMaterialInterface* baseMat;

	UPROPERTY()
		UMaterialInstanceDynamic* dmiMat;

	// Module 3
	UPROPERTY(EditAnywhere)
		UNiagaraSystem* colorP;

	// Module 2
	// Overlap Event
	UFUNCTION()
		void OnOverlapBegin(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
