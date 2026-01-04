// Fill out your copyright notice in the Description page of Project Settings.


#include "DungeonDoor.h"
#include "ProGencharacter.h"

// Sets default values
ADungeonDoor::ADungeonDoor()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	BaseMesh->SetVisibility(false);
	BaseMesh->SetupAttachment(RootComponent);

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("DoorCollision"));
	BoxCollision->SetupAttachment(BaseMesh);

	
	bIsUnavailable = false;
}

// Called when the game starts or when spawned
void ADungeonDoor::BeginPlay()
{
	Super::BeginPlay();
	
	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &ADungeonDoor::OnOverlapBegin);
}

void ADungeonDoor::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	
	if (bIsUnavailable)
	{
		AProGenCharacter* PGenCharacter = Cast<AProGenCharacter>(OtherActor);
		if (PGenCharacter != nullptr)
		{
			FVector NewSpawnLocation = AttachedDoor->BaseMesh->GetComponentLocation() 
				+ (AttachedDoor->BaseMesh->GetForwardVector() * 200);
			PGenCharacter->SetActorLocation(NewSpawnLocation);

			// Cast to Gamemode
			// Using the Attached Door's Parent Actor, its room, center mpa capture on the dungeon room
		}
	}
}

void ADungeonDoor::AttachDoor(ADungeonDoor* DoorToAttach)
{
	AttachedDoor = DoorToAttach;
	BaseMesh->SetVisibility(true);
	bIsUnavailable = true;
}

