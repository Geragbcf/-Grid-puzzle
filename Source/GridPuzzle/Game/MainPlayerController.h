#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MainPlayerController.generated.h"

UCLASS()
class GRIDPUZZLE_API AMainPlayerController : public APlayerController
{
    GENERATED_BODY()
public:
    AMainPlayerController();

    UPROPERTY(BlueprintReadWrite, Category = "AGameSettings|Setup") class AGridManager* GridManager;
    UPROPERTY(BlueprintReadWrite, Category = "AGameSettings|Setup") AActor* PlayerArrow;

    int32 PCol = 1, PRow = 1;
    bool bHasCube = false;
    int32 HeldState = 0;
    static constexpr int32 SIZE = 5;

    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
    void Move(int32 dCol, int32 dRow);
    void Interact();
    void CheckWin();

private:
    void OnMoveW() { Move(0, -1); }
    void OnMoveS() { Move(0, 1); }
    void OnMoveA() { Move(-1, 0); }
    void OnMoveD() { Move(1, 0); }
};