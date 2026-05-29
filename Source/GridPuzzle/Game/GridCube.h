#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridCube.generated.h"

UCLASS()
class GRIDPUZZLE_API AGridCube : public AActor
{
    GENERATED_BODY()
public:
    AGridCube();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AGameSettings|Cube")
    UStaticMeshComponent* CubeMesh;

    int32 CurrentState = 0;

    void SetState(int32 NewState, UMaterialInterface* Materials[]);
};