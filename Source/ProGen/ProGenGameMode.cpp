// Copyright Epic Games, Inc. All Rights Reserved.

#include "ProGenGameMode.h"
#include "ProGenCharacter.h"
#include "DungeonDoor.h"
#include "UObject/ConstructorHelpers.h"


AProGenGameMode::AProGenGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
	CurrentSeed = 0;
}

void AProGenGameMode::BeginPlay()
{
	PGenStream.Initialize(CurrentSeed);

	Super::BeginPlay();
}

void AProGenGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AProGenGameMode::GenerateDungeon()
{
	SpawnRoom(FVector::ZeroVector, NextRoomClass);
	while (SpawnedRooms.Num() < MaxNumRooms)
	{
		CurrentRoom = GetRandomCurrentRoom();
		if (!CurrentRoom)
		{
			UE_LOG(LogTemp, Warning, TEXT("There are no more rooms to generate from!"));
			break;
		}
		CurrentDoorPointIndex = CurrentRoom->GetRandomAvailableDoorPoint(PGenStream);
		if (CurrentDoorPointIndex < 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("There are no more doors to generate from!"));
			break;
		}
		NextRoomType = SelectRandomRoomType();
		if (IsRoomSpawnLocationValid())
		{
			SpawnRoom(NextSpawnLocation, NextRoomClass);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Room Spawn Location is Invalid"));
		}
	}
	AttachAllAttachableDoors();
}

void AProGenGameMode::SpawnRoom(FVector LocationToSpawn, TSubclassOf<ADungeonRoom> RoomToSpawn)
{
	if (!RoomToSpawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("Room Class does not exist, cannot spawn"));
		return;
	}
	
	ADungeonRoom* RoomSpawned = GetWorld()->SpawnActor<ADungeonRoom>(RoomToSpawn, LocationToSpawn, FRotator::ZeroRotator);
	
	if (NextRoomID == 0)	// If the spawned room is the first spawned, add it as the current room.
	{
		CurrentRoom = RoomSpawned;
		CurrentRoom->SetRoomID(NextRoomID);
		NextRoomID++;
		SpawnedRooms.Add(CurrentRoom);
		GeneratableRooms.Add(RoomSpawned);

	}
	else // If the room is not the first spawned, attach a pair of doors to the previous room and itself.
	{
		bool bRoomsAttached = AttachDoors(CurrentRoom, CurrentRoom->GetDoorPoints()[CurrentDoorPointIndex], RoomSpawned);
		if (!bRoomsAttached)
		{
			UE_LOG(LogTemp, Warning, TEXT("Spawned room could not attach."));
			return;
		}
		RoomSpawned->SetLengthFromSpawn(CurrentRoom->GetLengthFromSpawn() + 1);
		RoomSpawned->SetRoomID(NextRoomID);
		NextRoomID++;
		SpawnedRooms.Add(RoomSpawned);
		GeneratableRooms.Add(RoomSpawned);
	}
}

bool AProGenGameMode::AttachDoors(ADungeonRoom* RoomA, UArrowComponent* DoorPointA, ADungeonRoom* RoomB)
{
	ADungeonDoor* DoorB = RoomA->FindAttachableDoorAtIndex(CurrentDoorPointIndex, RoomB);

	if (!DoorB)
	{
		UE_LOG(LogTemp, Warning, TEXT("No attachable door B found!"));
		return false;
	}

	ADungeonDoor* DoorA = Cast<ADungeonDoor>(
		Cast<UChildActorComponent>(
			DoorPointA->GetChildComponent(0))->GetChildActor());
	if (!DoorA)
	{
		UE_LOG(LogTemp, Warning, TEXT("No attachable door A found!"));
		return false;
	}
	DoorA->AttachDoor(DoorB);
	DoorB->AttachDoor(DoorA);
	return true;
}

ADungeonRoom* AProGenGameMode::GetRandomCurrentRoom()
{
	while (GeneratableRooms.Num() != 0)
	{
		int32 Index = PGenStream.RandRange(0, GeneratableRooms.Num() - 1);
		if (GeneratableRooms[Index]->AreDoorPointsAvailable())
		{
			return GeneratableRooms[Index];
		}
		GeneratableRooms.RemoveAt(Index); // We can no longer generate from this room
	}
	
	return nullptr;
}

bool AProGenGameMode::IsRoomSpawnLocationValid()
{
	switch (NextRoomType)
	{
	case(EDungeonRoomType::Square):
		return SetSquareRoomSpawn();
	case(EDungeonRoomType::LargeSquare):
	case(EDungeonRoomType::Rectangle):
	case(EDungeonRoomType::LShaped):
		UE_LOG(LogTemp, Warning, TEXT("Room Type not implemented, cannot check validity"));
		return false;
	default:
		UE_LOG(LogTemp, Warning, TEXT("Unknown Room Type, cannot check validity"));
		return false;
	}
}

bool AProGenGameMode::SetSquareRoomSpawn()
{
	UArrowComponent* CurrenDoorPoint = CurrentRoom->GetDoorPoints()[CurrentDoorPointIndex];
	bool bIsX = false;
	bool bIsPositive = false;
	FVector EndLocation;
	const FName TraceTag("RoomTraceTag");
	FCollisionQueryParams CollisionParams;


	GetRoomTraceEndVector(CurrentRoom, CurrenDoorPoint, EndLocation, bIsX, bIsPositive);

	FVector StartLocation = CurrentRoom->GetDoorPoints()[CurrentDoorPointIndex]->GetComponentLocation();
	CollisionParams.TraceTag = TraceTag;
	CollisionParams.AddIgnoredActor(CurrentRoom);
	FHitResult OutHit;
	GetWorld()->DebugDrawTraceTag = TraceTag;

	bool bIsHit = GetWorld()->LineTraceSingleByChannel
	(
		OutHit,
		StartLocation,
		EndLocation,
		ECC_Visibility,
		CollisionParams
	);
	
	NextSpawnLocation = GetSpawnLocationFromEndVector(bIsX, bIsPositive, EndLocation);

	if (!bIsHit)
	{
		return true;
	}
	ADungeonRoom* OtherRoom = Cast<ADungeonRoom>(OutHit.GetActor());
	if (OtherRoom)
	{
		AttachDoors(CurrentRoom, CurrenDoorPoint, OtherRoom);
	}
	else
	{
		UE_LOG(LogTemp, Warning, 
			TEXT("False Hit! Something that isn't a room has been spawned in a possible room's location."));
	}


	return false;
}

void AProGenGameMode::GetRoomTraceEndVector(ADungeonRoom* StartingRoom, UArrowComponent* DoorPoint, 
	 FVector& OutEndVector, bool& OutIsX, bool& OutIsPositive)
{
	int32 Dot = 0;
	FVector StartingForwardVec = DoorPoint->GetForwardVector() * -1;
	FVector DoorPointLocation = DoorPoint->GetComponentLocation();

	float StartingGap = StartingRoom->GetDoorGap();
	FVector TraceMagnitude(
		StartingGap + StartingRoom->GetRoomSize().X,
		StartingGap + StartingRoom->GetRoomSize().Y,
		StartingRoom->GetRoomSize().Z);
	
	Dot = FMath::RoundToInt32(StartingForwardVec.Dot(FVector::UnitY()));

	if (Dot == 0) // X direction
	{
		Dot = FMath::RoundToInt32(StartingForwardVec.Dot(FVector::UnitX()));

		if (Dot > 0)
		{
			OutEndVector = FVector(DoorPointLocation.X + TraceMagnitude.X, DoorPointLocation.Y, DoorPointLocation.Z);
			OutIsX = true;
			OutIsPositive = true;
		}
		else
		{
			OutEndVector = FVector(DoorPointLocation.X - TraceMagnitude.X, DoorPointLocation.Y, DoorPointLocation.Z);
			OutIsX = true;
			OutIsPositive = false;
		}
	}
	else // Y Direction
	{
		if (Dot > 0) 
		{
			OutEndVector = FVector(DoorPointLocation.X , DoorPointLocation.Y + TraceMagnitude.Y, DoorPointLocation.Z);
			OutIsX = false;
			OutIsPositive = true;
		}
		else
		{
			OutEndVector = FVector(DoorPointLocation.X, DoorPointLocation.Y - TraceMagnitude.Y, DoorPointLocation.Z);
			OutIsX = false;
			OutIsPositive = false;
		}
	}
}

FVector AProGenGameMode::GetSpawnLocationFromEndVector(bool bIsX, bool bIsPositive, FVector EndVector)
{
	FVector SpawnLocation;
	if (bIsX)
	{
		if (bIsPositive)
		{
			SpawnLocation = FVector(EndVector.X - (CurrentRoom->GetRoomSize().X / 2.0), EndVector.Y, 0.0);
		}
		else
		{
			SpawnLocation = FVector(EndVector.X + (CurrentRoom->GetRoomSize().X / 2.0), EndVector.Y, 0.0);
		}
	}
	else
	{
		if (bIsPositive)
		{
			SpawnLocation = FVector(EndVector.X, EndVector.Y - (CurrentRoom->GetRoomSize().Y / 2.0), 0.0);
		}
		else
		{
			SpawnLocation = FVector(EndVector.X, EndVector.Y + (CurrentRoom->GetRoomSize().Y / 2.0), 0.0);
		}
	}
	return SpawnLocation;
}

void AProGenGameMode::AttachAllAttachableDoors()
{
	TArray<AActor*> IgnorableActors;
	for (ADungeonRoom* Room : SpawnedRooms)
	{
		IgnorableActors.Empty();
		if (!Room->AreDoorPointsAvailable()) continue;

		IgnorableActors.Add(Room);
		for (UArrowComponent* DoorPoint : Room->GetDoorPoints())
		{
			ADungeonDoor* DungeonDoor = Cast<ADungeonDoor>(
				Cast<UChildActorComponent>(DoorPoint->GetChildComponent(0))->GetChildActor());

			if (DungeonDoor->bIsUnavailable) continue;

			bool bIsX = false;
			bool bIsPositive = false;
			FVector EndLocation;
			FCollisionQueryParams CollisionParams;
			const FName TraceTag("RoomTraceTag");

			GetRoomTraceEndVector(Room, DoorPoint, EndLocation, bIsX, bIsPositive);

			FVector StartLocation = DoorPoint->GetComponentLocation();
			CollisionParams.TraceTag = TraceTag;
			CollisionParams.AddIgnoredActors(IgnorableActors);
			FHitResult OutHit;
			GetWorld()->DebugDrawTraceTag = TraceTag;

			bool bIsHit = GetWorld()->LineTraceSingleByChannel
			(
				OutHit,
				StartLocation,
				EndLocation,
				ECC_Visibility,
				CollisionParams
			);

			if (!bIsHit) continue;

			ADungeonRoom* OtherRoom = Cast<ADungeonRoom>(OutHit.GetActor());
			if (OtherRoom)
			{
				AttachDoors(Room, DoorPoint, OtherRoom);
			}
			else
			{
				UE_LOG(LogTemp, Warning,
					TEXT("AttachAllDoors: False Hit! Something that isn't a room has been spawned in a possible room's location. ObjectInQuestion: %s"), 
					*OtherRoom->GetName());
			}
		}
	}
}





