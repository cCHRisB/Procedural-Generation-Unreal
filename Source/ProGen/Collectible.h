// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProGenCharacter.h"
#include "Collectible.generated.h"

/** Delegate for when this collectible is picked up */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCollectiblePickedUpSignature, AProGenCharacter*, PlayerCharacter);

UCLASS(Abstract)
class PROGEN_API ACollectible : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACollectible();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	
	//
	FOnCollectiblePickedUpSignature OnCollectiblePickedUp;

	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
