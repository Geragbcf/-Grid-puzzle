#include "GridCube.h"
#include "Components/StaticMeshComponent.h"

AGridCube::AGridCube()
{
    PrimaryActorTick.bCanEverTick = false;
    CubeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CubeMesh"));
    RootComponent = CubeMesh;
    CubeMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AGridCube::SetState(int32 NewState, UMaterialInterface* Materials[])
{
    CurrentState = NewState;
    if (NewState == 0)
    {
        CubeMesh->SetVisibility(false, true);
        CubeMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
    else
    {
        CubeMesh->SetVisibility(true, true);
        CubeMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        
        if (NewState >= 1 && NewState <= 4 && Materials[NewState - 1])
        {
            CubeMesh->SetMaterial(0, Materials[NewState - 1]);
        }
        else UE_LOG(LogTemp, Error, TEXT("❌ Ошибка №3: GridCube не сушествуюший материал!"));
    }
}