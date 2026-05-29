#include "GridManager.h"
#include "Engine/World.h"

AGridManager::AGridManager() { PrimaryActorTick.bCanEverTick = false; }

void AGridManager::InitGrid()
{
    UMaterialInterface* Mats[4] = { MatBlack, MatBlue, MatGreen, MatRed };
    UWorld* World = GetWorld();
    if (!World || !CubeClass) return;

    const int32 InitialLayout[SIZE][SIZE] = {
        {2, 1, 0, 1, 3},
        {2, 0, 0, 0, 3},
        {3, 1, 4, 1, 4},
        {4, 4, 3, 3, 2},
        {2, 1, 4, 1, 2}
    };

    for (int32 r = 0; r < SIZE; ++r)
    {
        for (int32 c = 0; c < SIZE; ++c)
        {
            FVector Pos = GetGridPos(c, r);
            AGridCube* Cube = World->SpawnActor<AGridCube>(CubeClass, Pos, FRotator::ZeroRotator);
            if (Cube)
            {
                CubeRefs[r][c] = Cube;
                CurrentGrid[r][c] = InitialLayout[r][c];
                Cube->SetState(CurrentGrid[r][c], Mats);
            }
        }
    }
}

void AGridManager::SetState(int32 Col, int32 Row, int32 State)
{
    if (Col < 0 || Col >= SIZE || Row < 0 || Row >= SIZE) return;
    CurrentGrid[Row][Col] = State;
    UpdateCubeVisual(Col, Row);
}

void AGridManager::UpdateCubeVisual(int32 Col, int32 Row)
{
    if (!CubeRefs[Row][Col]) return;
    UMaterialInterface* Mats[4] = { MatBlack, MatBlue, MatGreen, MatRed };
    CubeRefs[Row][Col]->SetState(CurrentGrid[Row][Col], Mats);
}

int32 AGridManager::GetState(int32 Col, int32 Row) const { return CurrentGrid[Row][Col]; }

bool AGridManager::IsBlocked(int32 Col, int32 Row, bool bHasCube) const
{
    return bHasCube ? (CurrentGrid[Row][Col] != 0) : (CurrentGrid[Row][Col] == 1);
}

bool AGridManager::CheckWin() const
{
    for (int32 r = 0; r < SIZE; ++r)
        for (int32 c = 0; c < SIZE; ++c)
            if (CurrentGrid[r][c] != TargetGrid[r][c]) return false;
    return true;
}

FVector AGridManager::GetGridPos(int32 Col, int32 Row) const
{
    return FVector(Col * 200.f, Row * 200.f, 100.f);
}