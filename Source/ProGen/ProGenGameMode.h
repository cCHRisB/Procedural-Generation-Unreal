// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DungeonRoom.h"
#include "ProGenGameMode.generated.h"

UCLASS(minimalapi)
class AProGenGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AProGenGameMode();

public:

	/** Total number of rooms that can be spawned */
	UPROPERTY(EditDefaultsOnly, Category = "Dungeon Generation | General")
	int32 MaxNumRooms;

	/** List of Spawned Rooms */
	UPROPERTY(VisibleAnywhere, Category = "Dungeon Generation | General")
	TArray<TObjectPtr<ADungeonRoom>> SpawnedRooms;

	/** List of Spawned Rooms */
	UPROPERTY(VisibleAnywhere, Category = "Dungeon Generation | General")
	TArray<TObjectPtr<ADungeonRoom>> GeneratableRooms;

	/** Room we are currently generating from */
	UPROPERTY(VisibleAnywhere, Category = "Dungeon Generation | Current Room Details")
	TObjectPtr<ADungeonRoom> CurrentRoom;

	/** Door Point we are currently generating from */
	UPROPERTY(VisibleAnywhere, Category = "Dungeon Generation | Current Room Details")
	int32 CurrentDoorPointIndex;

	/** ID of the room that will spawn next */
	UPROPERTY(VisibleAnywhere, Category = "Dungeon Generation | Next Room Details")
	int32 NextRoomID;
	
	/** The type of room that will be spawned next*/
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dungeon Generation | Next Room Details")
	EDungeonRoomType NextRoomType;

	/** The class of the room that will be spawned next*/
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Dungeon Generation | Next Room Details")
	TSubclassOf<ADungeonRoom> NextRoomClass;

	/** The location of the room that will be spawned next */
	UPROPERTY(VisibleAnywhere, Category = "Dungeon Generation | Next Room Details")
	FVector NextSpawnLocation;

	/** The current seed for randomization */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dungeon Generation | Randomization")
	int32 CurrentSeed;
	
	/** Stream that controls randomization */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dungeon Generation | Randomization")
	FRandomStream PGenStream;

protected:

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	
	virtual void Tick(float DeltaTime) override;

	/** Generate a formulated dungeon based on a seed */
	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation | General")
	void GenerateDungeon();

	/* Spawn a room type */
	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation | General")
	void SpawnRoom(FVector LocationToSpawn, TSubclassOf<ADungeonRoom> RoomToSpawn);

	/** Attaches Room A at that DoorPoint to RoomB */
	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation | Door Attachment")
	bool AttachDoors(ADungeonRoom* RoomA, UArrowComponent* DoorPointA, ADungeonRoom* RoomB);

	/* Randomly picks from generatable rooms a room to generate from */
	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation | Randomization")
	ADungeonRoom* GetRandomCurrentRoom();

	/* Randomly picks from room types */
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent, Category = "Dungeon Generation | Randomization")
	EDungeonRoomType SelectRandomRoomType();
	
	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation | Room Spawn Validity")
	bool IsRoomSpawnLocationValid();

	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation | Room Spawn Validity")
	bool SetSquareRoomSpawn();

	/** Was a library function previously*/
	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation | Room Spawn Validity")
	void GetRoomTraceEndVector(ADungeonRoom* StartingRoom, UArrowComponent* DoorPoint,
		FVector& OutEndVector, bool& OutIsX, bool& OutIsPositive);
	
	UFUNCTION(BlueprintPure, Category = "Dungeon Generation | Room Spawn Validity")
	FVector GetSpawnLocationFromEndVector(bool IsX, bool IsPositive, FVector EndVector);

	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation | Room Spawn Validity")
	void AttachAllAttachableDoors();

};



