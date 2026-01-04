// Fill out your copyright notice in the Description page of Project Settings.


#include "DungeonRoom.h"

// Sets default values
ADungeonRoom::ADungeonRoom()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));

	IDDisplay = CreateDefaultSubobject<UTextRenderComponent>(TEXT("IdDisplay"));
	IDDisplay->SetupAttachment(RootComponent);
	IDDisplay->SetText(FText::FromString(TEXT("ID")));
	IDDisplay->SetHorizontalAlignment(EHorizTextAligment::EHTA_Center);
	IDDisplay->SetVerticalAlignment(EVerticalTextAligment::EVRTA_TextCenter);
	IDDisplay->SetXScale(50.0);
	IDDisplay->SetYScale(50.0);
	
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	BaseMesh->SetupAttachment(RootComponent);
	
	DoorPointArrows = CreateDefaultSubobject<USceneComponent>(TEXT("DoorPointArrows"));
	DoorPointArrows->SetupAttachment(BaseMesh);
}

// Called when the game starts or when spawned
void ADungeonRoom::BeginPlay()
{
	Super::BeginPlay();
}

void ADungeonRoom::OnConstruction(const FTransform& Transform)
{
	DoorPoints.Empty();
	TArray<USceneComponent*> SceneComponents;
	DoorPointArrows->GetChildrenComponents(false, SceneComponents);

	Algo::TransformIf( // Wow, a lambda function in C++, what could go wrong
		SceneComponents,
		DoorPoints,
		[](USceneComponent* Component) {return Cast<UArrowComponent>(Component) != nullptr; },
		[](USceneComponent* Component) {return Cast<UArrowComponent>(Component); }
	);
}

void ADungeonRoom::SetRoomID(int32 NewID)
{
	RoomID = NewID;
	IDDisplay->SetText(FText::FromString(FString::FromInt(RoomID)));
}

int32 ADungeonRoom::GetRandomAvailableDoorPoint(FRandomStream& RandomStream)
{
	if (DoorPoints.Num() == 0) return INDEX_NONE;

	TArray<int32> AvailableDoorPoints;
	AvailableDoorPoints.Reserve(DoorPoints.Num());

	for (int32 Index = 0; Index < DoorPoints.Num(); Index++)
	{
		const ADungeonDoor* DungeonDoor = Cast<ADungeonDoor>(
			Cast<UChildActorComponent>(
				DoorPoints[Index]->GetChildComponent(0))->GetChildActor());
		if (DungeonDoor && !DungeonDoor->bIsUnavailable) AvailableDoorPoints.Add(Index);
	}

	if (AvailableDoorPoints.Num() == 0) return INDEX_NONE;

	return AvailableDoorPoints[RandomStream.RandRange(0, AvailableDoorPoints.Num() - 1)];
}

ADungeonDoor* ADungeonRoom::FindAttachableDoorAtIndex(int32 DoorPointIndexA, ADungeonRoom* RoomB)
{
	UArrowComponent* DoorPointA = DoorPoints[DoorPointIndexA];
	float LeastDoorDistance = TNumericLimits<float>::Max();
	ADungeonDoor* DoorB = nullptr;

	for (UArrowComponent* DoorPointB : RoomB->GetDoorPoints())
	{
		if (!DoorPointB)
		{
			UE_LOG(LogTemp, Error, TEXT("DoorPointB is null"));
			continue;
		}

		UChildActorComponent* ChildActorComp = Cast<UChildActorComponent>(DoorPointB->GetChildComponent(0));
		if (!ChildActorComp)
		{
			UE_LOG(LogTemp, Warning, TEXT("Child component is not a UChildActorComponent"));
			continue;
		}

		AActor* ChildActor = ChildActorComp->GetChildActor();
		if (!ChildActor)
		{
			UE_LOG(LogTemp, Warning, TEXT("Child actor is null"));
			continue;
		}

		ADungeonDoor* DungeonDoor = Cast<ADungeonDoor>(ChildActor);
		if (!DungeonDoor)
		{
			UE_LOG(LogTemp, Error, TEXT("Child actor is not an ADungeonDoor"));
			continue;
		}

		if (DungeonDoor->bIsUnavailable)
		{
			UE_LOG(LogTemp, Display, TEXT("DungeonDoor is already active and cannot attach"));
			continue;
		}

		FVector ForwardVectorA = DoorPointA->GetForwardVector();
		FVector ForwardVectorB = DoorPointB->GetForwardVector();

		if (FMath::IsNearlyZero(FVector::DotProduct(ForwardVectorA, ForwardVectorB)))
		{
			UE_LOG(LogTemp, Display, TEXT("Doors are perpendicular and cannot attach"));
			continue;
		}
		if (ForwardVectorA.Equals(ForwardVectorB))
		{
			UE_LOG(LogTemp, Warning, TEXT("Doors are facing the same direction and cannot attach"));
			continue;
		}

		float DistAB = FVector::Dist(DoorPointA->GetComponentLocation(), DoorPointB->GetComponentLocation());
		if (LeastDoorDistance > DistAB)
		{
			LeastDoorDistance = DistAB;
			DoorB = DungeonDoor;
		}

	}
	return DoorB;
}

bool ADungeonRoom::AreDoorPointsAvailable()
{
	for (UArrowComponent* DoorPoint : DoorPoints)
	{
		if (!DoorPoint)
		{
			UE_LOG(LogTemp, Warning, TEXT("DoorPoint is null"));
			continue;
		}

		UChildActorComponent* ChildActorComp = Cast<UChildActorComponent>(DoorPoint->GetChildComponent(0));
		if (!ChildActorComp)
		{
			UE_LOG(LogTemp, Warning, TEXT("Child component is not a UChildActorComponent"));
			continue;
		}

		AActor* ChildActor = ChildActorComp->GetChildActor();
		if (!ChildActor)
		{
			UE_LOG(LogTemp, Warning, TEXT("Child actor is null"));
			continue;
		}

		ADungeonDoor* DungeonDoor = Cast<ADungeonDoor>(ChildActor);
		if (!DungeonDoor)
		{
			UE_LOG(LogTemp, Warning, TEXT("Child actor is not an ADungeonDoor"));
			continue;
		}

		if (!DungeonDoor->bIsUnavailable)
		{
			return true;
		}
	}
	return false;
}

