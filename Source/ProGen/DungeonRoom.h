// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TextRenderComponent.h"
#include "Components/ArrowComponent.h"
#include "DungeonDoor.h"
#include "DungeonRoom.generated.h"

UENUM(BlueprintType)
enum class EDungeonRoomType : uint8
{
	Square      UMETA(Tooltip = "1x1 unit square rooms"),
	LargeSquare UMETA(Tooltip = "2x2 unit square rooms"),
	Rectangle   UMETA(Tooltip = "2x1 unit rectangular rooms"),
	LShaped     UMETA(Tooltip = "(2x2) - 1 unit L-shaped rooms")
};


UCLASS()
class PROGEN_API ADungeonRoom : public AActor
{
	GENERATED_BODY()

	/** Displays this room's ID*/
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dungeon Generation", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTextRenderComponent> IDDisplay;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dungeon Room", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	/** Where all door points attach to */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dungeon Door", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USceneComponent> DoorPointArrows;

public:	
	// Sets default values for this actor's properties
	ADungeonRoom();

protected:

	/** The size of the room mesh in unreal units */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dungeon Generation")
	FVector RoomSize;

	/** Gap between the room and its door points */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dungeon Generation")
	float DoorGap;

	/** The type of room this room is (concerning generation) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dungeon Generation")
	EDungeonRoomType RoomType;

private:

	/** ID number of the room */
	UPROPERTY(VisibleAnywhere, Category = "Dungeon Generation")
	int32 RoomID;

	/** The number of rooms from spawn to this room */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Dungeon Generation", meta = (AllowPrivateAccess = "true"))
	int32 LengthFromSpawn;

	/** List of Door Points in the room. All arrows must face inward. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dungeon Generation", meta = (AllowPrivateAccess = "true"))
	TArray<TObjectPtr<UArrowComponent>> DoorPoints;

public:	
	
	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation")
	void SetRoomID(int32 NewID);

	/* From a given stream, randomly picks from DoorPoints a door point index to generate from */
	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation | Randomization")
	int32 GetRandomAvailableDoorPoint(FRandomStream& RandomStream);
	
	/** Finds Door B and attaches it to Door A vice versa */
	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation")
	ADungeonDoor* FindAttachableDoorAtIndex(int32 DoorPointIndexA, ADungeonRoom* RoomB);

	/** Checks if all Door Points for this room is interactable, if one point is not interactable, the room is not (fully) interactable */
	UFUNCTION(BlueprintCallable, Category = "Dungeon Generation")
	bool AreDoorPointsAvailable();
	
	float GetDoorGap() const { return DoorGap; };

	FVector GetRoomSize() const { return RoomSize; };

	int32 GetLengthFromSpawn() const { return LengthFromSpawn; };

	void SetLengthFromSpawn(int32 NewLength) { LengthFromSpawn = NewLength; };

	const TArray<TObjectPtr<UArrowComponent>>& GetDoorPoints() const { return DoorPoints; };

protected:

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Called at the end of ExecuteConstruction, which calls the blueprint construction script
	virtual void OnConstruction(const FTransform& Transform) override;



};
