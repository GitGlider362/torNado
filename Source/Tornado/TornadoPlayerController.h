#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TornadoPlayerController.generated.h"

UCLASS()
class TORNADO_API ATornadoPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

private:
    class ATornadoGameMode* GetTornadoGameMode() const;
    void SelectMastOne();
    void SelectMastTwo();
    void SelectMastThree();
    void TurnBearingDown();
    void TurnBearingUp();
    void OnTriangulate();
    void OnWarnStations();
    void OnFileReport();
    void OnUpgradeWalls();
    void OnUpgradeInstruments();
    void OnPatchStation();
    void OnEatMeal();
    void OnReadAnemometer();
    void OnSleep();

    TSharedPtr<class SWidget> StatusPanel;
};
