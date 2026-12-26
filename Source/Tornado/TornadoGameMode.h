#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TornadoGameMode.generated.h"

UCLASS()
class TORNADO_API ATornadoGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ATornadoGameMode();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    FString GetHUDText() const;
    void AdjustBearing(float Degrees);
    void SelectStation(int32 StationIndex);
    void SubmitForecast();
    void SendWarning();
    void FileReport();
    void UpgradeWalls();
    void UpgradeInstruments();
    void PatchStation();
    void ReadAnemometer();
    void EatMeal();
    void SleepUntilMorning();

private:
    void BuildDesertStation();
    void BuildStormVisual();
    void BeginShift();
    void ResolveShift();
    void SetMessage(const FString& Message);
    FVector2D GetPredictedStormPosition() const;
    bool IsStormThreatening(const FVector2D& Position, float RadiusCm) const;
    FVector2D Triangulate() const;

    int32 Day = 1;
    int32 Cash = 180;
    int32 Research = 0;
    int32 WallLevel = 0;
    int32 InstrumentLevel = 1;
    int32 PatchedHoles = 0;
    int32 SelectedStation = 0;
    int32 ReportsFiled = 0;
    int32 Nourishment = 75;
    float StationIntegrity = 100.0f;
    float WindSpeedMph = 0.0f;
    float MeasuredWindMph = 0.0f;
    float ForecastErrorKm = -1.0f;
    bool bForecastFiled = false;
    bool bWarningSent = false;
    bool bReportFiled = false;
    bool bWindMeasured = false;
    bool bGameOver = false;
    bool bVictory = false;
    FVector2D StormPosition = FVector2D::ZeroVector;
    FVector2D StormDrift = FVector2D::ZeroVector;
    FVector2D ForecastPosition = FVector2D::ZeroVector;
    TArray<FVector2D> StationBearings;
    TArray<float> MeasuredBearings;
    UPROPERTY()
    TArray<TObjectPtr<AActor>> StormVisuals;
    TArray<FVector> StormVisualOffsets;
    float ShiftStartTime = 0.0f;
    FString TelegraphMessage;
    FString LastActionMessage;
};
