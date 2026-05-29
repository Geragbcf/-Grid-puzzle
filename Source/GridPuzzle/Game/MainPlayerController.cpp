#include "MainPlayerController.h"
#include "GridManager.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Camera/CameraActor.h"
#include "GameFramework/Actor.h"

AMainPlayerController::AMainPlayerController()
{
    bShowMouseCursor = false;
    bEnableClickEvents = false;
}

void AMainPlayerController::BeginPlay()
{
    Super::BeginPlay();
    UWorld* World = GetWorld();
    if (!World) return;

    TArray<AActor*> Cameras;
    UGameplayStatics::GetAllActorsOfClass(World, ACameraActor::StaticClass(), Cameras);
    if (Cameras.Num() > 0)
    {
        SetViewTarget(Cameras[0]);
        UE_LOG(LogTemp, Log, TEXT("📷 Камера зафиксирована."));
    }

    TArray<AActor*> Managers;
    UGameplayStatics::GetAllActorsOfClass(World, AGridManager::StaticClass(), Managers);
    if (Managers.Num() > 0) GridManager = Cast<AGridManager>(Managers[0]);
    else { UE_LOG(LogTemp, Error, TEXT("❌ Ошибка №2: GridManager не найден!")); return; }

    TArray<AActor*> Arrows;
    UGameplayStatics::GetAllActorsWithTag(World, FName("PlayerArrow"), Arrows);
    if (Arrows.Num() > 0) PlayerArrow = Arrows[0];
    else { UE_LOG(LogTemp, Warning, TEXT("❌ Ошибка №3: PlayerArrow не найден! Проверь тег.")); }

    GridManager->InitGrid();
    if (PlayerArrow) PlayerArrow->SetActorLocation(GridManager->GetGridPos(PCol, PRow));
    
    SetInputMode(FInputModeGameOnly());
    bShowMouseCursor = false;
}

void AMainPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (InputComponent)
    {
        InputComponent->BindKey(EKeys::W, IE_Pressed, this, &AMainPlayerController::OnMoveW);
        InputComponent->BindKey(EKeys::S, IE_Pressed, this, &AMainPlayerController::OnMoveS);
        InputComponent->BindKey(EKeys::A, IE_Pressed, this, &AMainPlayerController::OnMoveA);
        InputComponent->BindKey(EKeys::D, IE_Pressed, this, &AMainPlayerController::OnMoveD);
        InputComponent->BindKey(EKeys::E, IE_Pressed, this, &AMainPlayerController::Interact);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("❌ Ошибка №1: InputComponent == nullptr!"));
    }
}

void AMainPlayerController::Move(int32 dCol, int32 dRow)
{
    if (!GridManager || !PlayerArrow) return;

    int32 NC = PCol + dCol;
    int32 NR = PRow + dRow;

    if (NC < 0 || NC >= SIZE || NR < 0 || NR >= SIZE) return;
    if (GridManager->IsBlocked(NC, NR, bHasCube)) return;

    if (bHasCube)
    {
        GridManager->SetState(PCol, PRow, 0);
        GridManager->SetState(NC, NR, HeldState);
    }

    PCol = NC;
    PRow = NR;
    PlayerArrow->SetActorLocation(GridManager->GetGridPos(PCol, PRow));
}

void AMainPlayerController::Interact()
{
    if (!GridManager || !PlayerArrow) return;
    
    int32 CellState = GridManager->GetState(PCol, PRow);

    if (!bHasCube && CellState >= 2 && CellState <= 4)
    {
        bHasCube = true;
        HeldState = CellState;
    }
    else if (bHasCube)
    {
        GridManager->SetState(PCol, PRow, HeldState);
        HeldState = 0;
        bHasCube = false;
    }
    CheckWin();
}

void AMainPlayerController::CheckWin()
{
    if (GridManager->CheckWin())
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("ПОБЕДА!"));
    }
}