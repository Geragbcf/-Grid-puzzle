#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridCube.h"
#include "GridManager.generated.h"

UCLASS()
class GRIDPUZZLE_API AGridManager : public AActor
{
    GENERATED_BODY()
public:
    AGridManager();

    UPROPERTY(EditAnywhere, Category = "AGameSettings|Materials") UMaterialInterface* MatBlack;
    UPROPERTY(EditAnywhere, Category = "AGameSettings|Materials") UMaterialInterface* MatBlue;
    UPROPERTY(EditAnywhere, Category = "AGameSettings|Materials") UMaterialInterface* MatGreen;
    UPROPERTY(EditAnywhere, Category = "AGameSettings|Materials") UMaterialInterface* MatRed;

    UPROPERTY(EditAnywhere, Category = "AGameSettings|Setup") TSubclassOf<AGridCube> CubeClass;

    static constexpr int32 SIZE = 5;
    int32 CurrentGrid[SIZE][SIZE] = { {0} };
    int32 TargetGrid[SIZE][SIZE] = {
        {2, 1, 3, 1, 4},
        {2, 0, 3, 0, 4},
        {2, 1, 3, 1, 4},
        {2, 0, 3, 0, 4},
        {2, 1, 3, 1, 4}
    };
    AGridCube* CubeRefs[SIZE][SIZE] = {};

    UFUNCTION(BlueprintCallable) void InitGrid();
    void SetState(int32 Col, int32 Row, int32 State);
    int32 GetState(int32 Col, int32 Row) const;
    bool IsBlocked(int32 Col, int32 Row, bool bHasCube) const;
    bool CheckWin() const;
    FVector GetGridPos(int32 Col, int32 Row) const;

private:
    void UpdateCubeVisual(int32 Col, int32 Row);
};