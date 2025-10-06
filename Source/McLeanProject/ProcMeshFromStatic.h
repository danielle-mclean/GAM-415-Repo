// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProceduralMeshComponent.h" // Module 4
#include "ProcMeshFromStatic.generated.h"

UCLASS()
class MCLEANPROJECT_API AProcMeshFromStatic : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AProcMeshFromStatic();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Module 4 x2
	virtual void PostActorCreated() override;

	virtual void PostLoad() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

// Module 4 x7

	UPROPERTY()
		TArray<FVector> Vertices;

	UPROPERTY()
		TArray<int> Triangles;

	UPROPERTY()
		TArray<FVector> Normals;

	TArray<FVector2D> UV0;

	UPROPERTY()
		TArray<FLinearColor> VertexColors;

	TArray<FColor> UpVertexColors;

	TArray<FProcMeshTangent> Tangents;

	UPROPERTY(EditAnywhere)
		UStaticMeshComponent* baseMesh;

// Module 4
private:
	UProceduralMeshComponent* procMesh;
	void GetMeshData();
	void CreateMesh();
};
