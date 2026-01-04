// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "DungeonDoor.generated.h"

UCLASS()
class PROGEN_API ADungeonDoor : public AActor
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UBoxComponent> BoxCollision;

public:	
	// Sets default values for this actor's properties
	ADungeonDoor();

	/** The other door this actor leads to */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TObjectPtr<ADungeonDoor> AttachedDoor;

	/** Is this door allowed to be seen and used? */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	bool bIsUnavailable;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void AttachDoor(ADungeonDoor* DoorToAttach);
};
