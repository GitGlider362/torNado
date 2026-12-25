#include "TornadoGameMode.h"

#include "TornadoCharacter.h"
#include "TornadoPlayerController.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/LightComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/SkyLight.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

namespace
{
    const FVector2D StationLocations[] = {
        FVector2D(-25000000.0f, -15000000.0f),
        FVector2D(26000000.0f, -13000000.0f),
        FVector2D(0.0f, 28000000.0f)
    };

    AStaticMeshActor* AddStationPiece(
        UWorld* World,
        UStaticMesh* Mesh,
        UMaterialInterface* Material,
        const FVector& Location,
        const FVector& Scale,
        const FRotator& Rotation,
        const FLinearColor& Color)
    {
        if (!World || !Mesh)
        {
            return nullptr;
        }

        AStaticMeshActor* Piece = World->SpawnActor<AStaticMeshActor>(Location, Rotation);
        if (!Piece)
        {
            return nullptr;
        }

        UStaticMeshComponent* Component = Piece->GetStaticMeshComponent();
        Component->SetStaticMesh(Mesh);
        Piece->SetActorScale3D(Scale / 100.0f);
        Component->SetMobility(EComponentMobility::Movable);
        if (Material)
        {
            UMaterialInstanceDynamic* DynamicMaterial =
                UMaterialInstanceDynamic::Create(Material, Piece);
            DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), Color);
            DynamicMaterial->SetVectorParameterValue(TEXT("Color"), Color);
            Component->SetMaterial(0, DynamicMaterial);
        }
        return Piece;
    }

    float BearingTo(const FVector2D& From, const FVector2D& To)
    {
        return FMath::RadiansToDegrees(FMath::Atan2(To.Y - From.Y, To.X - From.X));
    }
}

ATornadoGameMode::ATornadoGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = ATornadoCharacter::StaticClass();
    PlayerControllerClass = ATornadoPlayerController::StaticClass();
    StationBearings.Append(StationLocations, UE_ARRAY_COUNT(StationLocations));
    MeasuredBearings.SetNum(UE_ARRAY_COUNT(StationLocations));
}

void ATornadoGameMode::BeginPlay()
{
    Super::BeginPlay();
    BuildDesertStation();
    BeginShift();
}

void ATornadoGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!GetWorld())
    {
        return;
    }

    constexpr float VisualTravelTime = 90.0f;
    constexpr float WorldScale = 0.004f;
    const float Progress = FMath::Clamp(
        (GetWorld()->GetTimeSeconds() - ShiftStartTime) / VisualTravelTime, 0.0f, 1.0f);
    const FVector2D StormAtTime = StormPosition + StormDrift * Progress;
    const FVector Anchor(StormAtTime.X * WorldScale, StormAtTime.Y * WorldScale, 0.0f);
    for (int32 Index = 0; Index < StormVisuals.Num(); ++Index)
    {
        if (IsValid(StormVisuals[Index]) && StormVisualOffsets.IsValidIndex(Index))
        {
            StormVisuals[Index]->SetActorLocation(Anchor + StormVisualOffsets[Index]);
        }
    }
}

void ATornadoGameMode::BuildDesertStation()
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    UStaticMesh* Cylinder = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    UStaticMesh* Cone = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cone.Cone"));
    UStaticMesh* Sphere = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    UMaterialInterface* Material = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (!Material)
    {
        Material = LoadObject<UMaterialInterface>(
            nullptr, TEXT("/Engine/EngineMaterials/DefaultMaterial.DefaultMaterial"));
    }

    const FLinearColor Sand(0.58f, 0.36f, 0.17f);
    const FLinearColor Adobe(0.54f, 0.25f, 0.16f);
    const FLinearColor PaleAdobe(0.72f, 0.47f, 0.29f);
    const FLinearColor Teal(0.16f, 0.42f, 0.42f);
    const FLinearColor DarkMetal(0.13f, 0.17f, 0.17f);
    const FLinearColor WarmGlass(0.97f, 0.61f, 0.25f);

    AddStationPiece(World, Cube, Material, FVector(0, 0, -80), FVector(2000000, 2000000, 100), FRotator::ZeroRotator, Sand);

    FRandomStream Random(63073);
    for (int32 Index = 0; Index < 24; ++Index)
    {
        const float X = Random.FRandRange(-8200.0f, 8200.0f);
        const float Y = Random.FRandRange(-8200.0f, 8200.0f);
        const float Height = Random.FRandRange(450.0f, 2300.0f);
        const FLinearColor MesaColor = Index % 2 == 0 ? Adobe : Sand * 0.8f;
        AddStationPiece(
            World, Cube, Material, FVector(X, Y, -80.0f + Height * 0.5f),
            FVector(Random.FRandRange(150.0f, 500.0f), Random.FRandRange(150.0f, 500.0f), Height),
            FRotator(0.0f, Random.FRandRange(0.0f, 30.0f), 0.0f), MesaColor);
    }

    AddStationPiece(World, Cube, Material, FVector(0, 0, 55), FVector(2700, 2300, 40), FRotator::ZeroRotator, DarkMetal);
    AddStationPiece(World, Cube, Material, FVector(0, 0, 480), FVector(2450, 2050, 50), FRotator::ZeroRotator, PaleAdobe);
    AddStationPiece(World, Cube, Material, FVector(0, 0, 975), FVector(2050, 1850, 50), FRotator::ZeroRotator, DarkMetal);

    for (int32 Story = 0; Story < 2; ++Story)
    {
        const float WallCenterZ = Story == 0 ? 265.0f : 735.0f;
        const float WallHeight = Story == 0 ? 390.0f : 440.0f;
        const float HalfWidth = Story == 0 ? 1150.0f : 920.0f;
        const float HalfDepth = Story == 0 ? 950.0f : 800.0f;
        const FLinearColor WallColor = Story == 0 ? Adobe : PaleAdobe;
        const FVector WestWall(-HalfWidth, 0, WallCenterZ);
        const FVector EastWall(HalfWidth, 0, WallCenterZ);
        AddStationPiece(World, Cube, Material, WestWall + FVector(0, -580, 0),
            FVector(100, HalfDepth * 0.78f, WallHeight), FRotator::ZeroRotator, WallColor);
        AddStationPiece(World, Cube, Material, WestWall + FVector(0, 580, 0),
            FVector(100, HalfDepth * 0.78f, WallHeight), FRotator::ZeroRotator, WallColor);
        AddStationPiece(World, Cube, Material, EastWall,
            FVector(100, HalfDepth * 2.0f, WallHeight), FRotator::ZeroRotator, WallColor);
        AddStationPiece(World, Cube, Material, FVector(0, HalfDepth, WallCenterZ),
            FVector(HalfWidth * 2.0f, 100, WallHeight), FRotator::ZeroRotator, WallColor);
        if (Story == 0)
        {
            AddStationPiece(World, Cube, Material, FVector(-690, -HalfDepth, WallCenterZ),
                FVector(520, 100, WallHeight), FRotator::ZeroRotator, WallColor);
            AddStationPiece(World, Cube, Material, FVector(690, -HalfDepth, WallCenterZ),
                FVector(520, 100, WallHeight), FRotator::ZeroRotator, WallColor);
        }
        else
        {
            AddStationPiece(World, Cube, Material, FVector(0, -HalfDepth, WallCenterZ),
                FVector(HalfWidth * 2.0f, 100, WallHeight), FRotator::ZeroRotator, WallColor);
        }

        const float GlassY = -HalfDepth - 56.0f;
        AddStationPiece(World, Cube, Material, FVector(500, GlassY, WallCenterZ + 30),
            FVector(200, 18, 170), FRotator::ZeroRotator, Story == 0 ? Teal : WarmGlass);
        AddStationPiece(World, Cube, Material, FVector(-500, HalfDepth + 56.0f, WallCenterZ + 30),
            FVector(200, 18, 170), FRotator::ZeroRotator, Story == 0 ? Teal : WarmGlass);
    }

    AddStationPiece(World, Cube, Material, FVector(0, 0, 1180), FVector(760, 760, 360), FRotator::ZeroRotator, DarkMetal);
    AddStationPiece(World, Cylinder, Material, FVector(0, 0, 1410), FVector(500, 500, 120), FRotator::ZeroRotator, Teal);
    AddStationPiece(World, Sphere, Material, FVector(0, 0, 1515), FVector(370, 370, 370), FRotator::ZeroRotator, WarmGlass);
    AddStationPiece(World, Cone, Material, FVector(0, 0, 1690), FVector(460, 460, 180), FRotator::ZeroRotator, DarkMetal);

    AddStationPiece(World, Cube, Material, FVector(0, 0, 245), FVector(20, 1200, 360), FRotator::ZeroRotator, WarmGlass);
    AddStationPiece(World, Cube, Material, FVector(1360, 0, 340), FVector(20, 520, 160), FRotator::ZeroRotator, Adobe);

    for (int32 Index = 0; Index < 10; ++Index)
    {
        const float X = -1900.0f + Index * 420.0f;
        AddStationPiece(World, Cube, Material, FVector(X, 1240, 230), FVector(350, 55, 45), FRotator(0, 0, Index % 2 == 0 ? 7.0f : -5.0f), DarkMetal);
        AddStationPiece(World, Cube, Material, FVector(X + 50, -1240, 680), FVector(280, 50, 40), FRotator(0, 0, 9.0f), DarkMetal);
    }

    AddStationPiece(World, Cube, Material, FVector(-1180, 0, 95), FVector(850, 700, 35), FRotator::ZeroRotator, DarkMetal);
    for (int32 Step = 0; Step < 8; ++Step)
    {
        AddStationPiece(World, Cube, Material,
            FVector(-500.0f + Step * 125.0f, 430.0f - Step * 115.0f, 135.0f + Step * 48.0f),
            FVector(170, 300, 45), FRotator::ZeroRotator, DarkMetal);
    }
    AddStationPiece(World, Cylinder, Material, FVector(0, 0, 180), FVector(150, 150, 200), FRotator::ZeroRotator, DarkMetal);
    AddStationPiece(World, Cube, Material, FVector(400, 220, 185), FVector(900, 460, 30), FRotator::ZeroRotator, DarkMetal);

    if (ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(FVector(0, 0, 12000), FRotator(-32, -35, 0)))
    {
        Sun->GetLightComponent()->SetIntensity(9.0f);
        Sun->GetLightComponent()->SetLightColor(FLinearColor(1.0f, 0.77f, 0.52f));
    }
    if (ASkyLight* Sky = World->SpawnActor<ASkyLight>(FVector::ZeroVector, FRotator::ZeroRotator))
    {
        Sky->GetLightComponent()->SetIntensity(0.8f);
        Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
        Sky->GetLightComponent()->SetRealTimeCapture(true);
    }
    if (AExponentialHeightFog* Fog = World->SpawnActor<AExponentialHeightFog>())
    {
        Fog->GetComponent()->SetFogDensity(0.007f);
        Fog->GetComponent()->SetFogInscatteringColor(FLinearColor(0.83f, 0.57f, 0.35f));
        Fog->GetComponent()->SetVolumetricFog(true);
    }

    World->SpawnActor<APlayerStart>(FVector(-1800, 0, 160), FRotator(0, 0, 0));

    AddStationPiece(World, Cylinder, Material, FVector(1800, 1250, 1160), FVector(38, 38, 1300), FRotator::ZeroRotator, DarkMetal);
    AddStationPiece(World, Cube, Material, FVector(1800, 1250, 2380), FVector(18, 1200, 18), FRotator::ZeroRotator, Teal);
    AddStationPiece(World, Cube, Material, FVector(1800, 1250, 1160), FVector(1250, 18, 18), FRotator::ZeroRotator, Teal);

}

void ATornadoGameMode::BeginShift()
{
    bForecastFiled = false;
    bWarningSent = false;
    bReportFiled = false;
    bWindMeasured = false;
    ForecastErrorKm = -1.0f;
    SelectedStation = 0;

    FRandomStream Random(Day * 731 + 1963);
    const float Distance = Day >= 74 ? 38000000.0f : Random.FRandRange(6000000.0f, 20000000.0f);
    const float Angle = Random.FRandRange(-PI, PI);
    StormPosition = FVector2D(FMath::Cos(Angle), FMath::Sin(Angle)) * Distance;
    const float TowardBaseAngle = FMath::Atan2(-StormPosition.Y, -StormPosition.X);
    const float DriftAngle = Day >= 74
        ? TowardBaseAngle
        : TowardBaseAngle + Random.FRandRange(-0.65f, 0.65f);
    const float DriftDistance = Day >= 74 ? 30000000.0f : Random.FRandRange(9000000.0f, 25000000.0f);
    StormDrift = FVector2D(FMath::Cos(DriftAngle), FMath::Sin(DriftAngle)) * DriftDistance;
    WindSpeedMph = Day >= 74 ? 185.0f : Random.FRandRange(48.0f, 138.0f);
    ShiftStartTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;

    for (int32 Index = 0; Index < StationBearings.Num(); ++Index)
    {
        const float TrueBearing = BearingTo(StationBearings[Index], StormPosition);
        const float Error = Random.FRandRange(-0.8f, 0.8f) / InstrumentLevel;
        MeasuredBearings[Index] = FMath::UnwindDegrees(TrueBearing + Error);
    }

    BuildStormVisual();

    const bool bTornadoWarning = Day >= 74 || Random.FRand() < 0.76f;
    TelegraphMessage = Day >= 74
        ? TEXT("URGENT - BLACK CLOUD WALL APPROACHING. ALL STATIONS REPORT EXTREME ROTATION.")
        : bTornadoWarning
            ? FString::Printf(TEXT("URGENT WIRE: FUNNEL REPORTED. WIND %d MPH. TRIANGULATE AND WARN THE VALLEY."),
                FMath::RoundToInt(WindSpeedMph))
            : TEXT("WIRE RECEIVED: PRESSURE FALLING WEST OF THE RANGE. KEEP THE ANEMOMETER TURNING.");
    LastActionMessage = Day >= 74
        ? TEXT("Day 74: the Great Cyclone is on the horizon. This is the last shift.")
        : TEXT("The telegraph is warm. Take bearings from all three relay masts.");
}

FString ATornadoGameMode::GetHUDText() const
{
    const FString ForecastLine = bForecastFiled
        ? FString::Printf(TEXT("TRIANGULATION  %.1f km error  |  forecast %s"),
            ForecastErrorKm, ForecastErrorKm <= 12.0f ? TEXT("RELIABLE") : TEXT("UNCERTAIN"))
        : FString::Printf(TEXT("Mast bearings  1: %+.1f  2: %+.1f  3: %+.1f degrees"),
            MeasuredBearings.IsValidIndex(0) ? MeasuredBearings[0] : 0.0f,
            MeasuredBearings.IsValidIndex(1) ? MeasuredBearings[1] : 0.0f,
            MeasuredBearings.IsValidIndex(2) ? MeasuredBearings[2] : 0.0f);

    const FString Objectives = bGameOver
        ? (bVictory ? TEXT("73 DAYS SURVIVED. ALEX FEEDMAN LIVES. THE STATIONS RECEIVED YOUR FINAL WARNING.")
                    : TEXT("THE STATION HAS FALLEN."))
        : (Day >= 74
            ? TEXT("FINAL OBJECTIVE: survive the Great Cyclone and transmit one last warning.")
            : TEXT("SHIFT ORDERS: measure the wind, triangulate the funnel, warn the other stations, file a typed report."));
    const FString WindReading = bWindMeasured
        ? FString::Printf(TEXT("%3.0f MPH"), MeasuredWindMph)
        : TEXT("---");

    return FString::Printf(
        TEXT("STORMWATCH  /  ARIZONA TERRITORIAL WEATHER SERVICE  /  1963\n")
        TEXT("ALEX FEEDMAN    |    DAY %02d / 74    |    ANEMOMETER %s\n")
        TEXT("TELEGRAPH: %s\n\n")
        TEXT("%s\n")
        TEXT("Forecast: %s\n")
        TEXT("STATION  %3.0f%%    WALLS %d    PATCHES %d    ANEMOMETER Mk %d\n")
        TEXT("PAY $%d    RESEARCH %d    RATIONS %d%%    REPORTS %d\n")
        TEXT("LAST: %s\n\n")
        TEXT("WASD move | Mouse look | Space jump | 1/2/3 select mast | [ ] adjust bearing\n")
        TEXT("C measure wind | T triangulate | G warn | R report | U reinforce | V instrument | H patch\n")
        TEXT("E eat | F sleep"),
        Day, *WindReading,
        *TelegraphMessage, *Objectives, *ForecastLine,
        FMath::Max(0.0f, StationIntegrity), WallLevel, PatchedHoles, InstrumentLevel,
        Cash, Research, Nourishment, ReportsFiled, *LastActionMessage);
}

void ATornadoGameMode::SetMessage(const FString& Message)
{
    LastActionMessage = Message;
}

void ATornadoGameMode::SelectStation(int32 StationIndex)
{
    if (!bGameOver && StationIndex >= 0 && StationIndex < StationBearings.Num())
    {
        SelectedStation = StationIndex;
        SetMessage(FString::Printf(TEXT("Mast %d selected. Adjust its measured bearing with [ and ]."), StationIndex + 1));
    }
}

void ATornadoGameMode::AdjustBearing(float Degrees)
{
    if (!bGameOver && !bForecastFiled && MeasuredBearings.IsValidIndex(SelectedStation))
    {
        MeasuredBearings[SelectedStation] = FMath::UnwindDegrees(MeasuredBearings[SelectedStation] + Degrees);
        SetMessage(FString::Printf(TEXT("Mast %d bearing set to %+.1f degrees."), SelectedStation + 1, MeasuredBearings[SelectedStation]));
    }
}

FVector2D ATornadoGameMode::Triangulate() const
{
    double XX = 0.0;
    double XY = 0.0;
    double YY = 0.0;
    double BX = 0.0;
    double BY = 0.0;

    for (int32 Index = 0; Index < StationBearings.Num(); ++Index)
    {
        const double Angle = FMath::DegreesToRadians(MeasuredBearings[Index]);
        const double NX = -FMath::Sin(Angle);
        const double NY = FMath::Cos(Angle);
        const double Projection = NX * StationBearings[Index].X + NY * StationBearings[Index].Y;
        XX += NX * NX;
        XY += NX * NY;
        YY += NY * NY;
        BX += NX * Projection;
        BY += NY * Projection;
    }

    const double Determinant = XX * YY - XY * XY;
    if (FMath::Abs(Determinant) < 1.0e-8)
    {
        return FVector2D::ZeroVector;
    }
    return FVector2D((BX * YY - BY * XY) / Determinant, (BY * XX - BX * XY) / Determinant);
}

FVector2D ATornadoGameMode::GetPredictedStormPosition() const
{
    return Triangulate() + StormDrift;
}

void ATornadoGameMode::BuildStormVisual()
{
    for (AActor* Visual : StormVisuals)
    {
        if (IsValid(Visual))
        {
            Visual->Destroy();
        }
    }
    StormVisuals.Reset();
    StormVisualOffsets.Reset();

    UWorld* World = GetWorld();
    UStaticMesh* Cone = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cone.Cone"));
    UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    UMaterialInterface* Material = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (!Material)
    {
        Material = LoadObject<UMaterialInterface>(
            nullptr, TEXT("/Engine/EngineMaterials/DefaultMaterial.DefaultMaterial"));
    }
    if (!World || !Cone || !Cube)
    {
        return;
    }

    constexpr float WorldScale = 0.004f;
    const FVector FunnelCenter(StormPosition.X * WorldScale, StormPosition.Y * WorldScale, 0.0f);
    const FLinearColor StormColor(0.12f, 0.15f, 0.17f);
    const FLinearColor DustColor(0.42f, 0.25f, 0.15f);
    if (AActor* Funnel = AddStationPiece(
        World, Cone, Material,
        FunnelCenter + FVector(0.0f, 0.0f, 11000.0f),
        FVector(15000.0f, 15000.0f, 22000.0f),
        FRotator::ZeroRotator, StormColor))
    {
        StormVisuals.Add(Funnel);
        StormVisualOffsets.Add(FVector(0.0f, 0.0f, 11000.0f));
    }
    if (AActor* DustCloud = AddStationPiece(
        World, Cone, Material, FunnelCenter + FVector(0.0f, 0.0f, 900.0f),
        FVector(10500.0f, 10500.0f, 2800.0f), FRotator::ZeroRotator, DustColor))
    {
        StormVisuals.Add(DustCloud);
        StormVisualOffsets.Add(FVector(0.0f, 0.0f, 900.0f));
    }
    for (int32 Index = 0; Index < 8; ++Index)
    {
        const float Angle = Index * 45.0f;
        const FVector DebrisOffset(
            FMath::Cos(FMath::DegreesToRadians(Angle)) * 5200.0f,
            FMath::Sin(FMath::DegreesToRadians(Angle)) * 5200.0f,
            650.0f + (Index % 3) * 300.0f);
        if (AActor* Debris = AddStationPiece(
            World, Cube, Material, FunnelCenter + DebrisOffset,
            FVector(1100.0f, 180.0f, 160.0f), FRotator(0.0f, Angle, 20.0f), DustColor))
        {
            StormVisuals.Add(Debris);
            StormVisualOffsets.Add(DebrisOffset);
        }
    }
}

bool ATornadoGameMode::IsStormThreatening(const FVector2D& Position, float RadiusCm) const
{
    const FVector2D End = Position + StormDrift * 2.5f;
    const FVector2D Segment = End - Position;
    const float SegmentLengthSquared = Segment.SizeSquared();
    const float Alpha = SegmentLengthSquared > 0.0f
        ? FMath::Clamp(FVector2D::DotProduct(-Position, Segment) / SegmentLengthSquared, 0.0f, 1.0f)
        : 0.0f;
    return FVector2D::Distance(Position + Segment * Alpha, FVector2D::ZeroVector) <= RadiusCm;
}

void ATornadoGameMode::SubmitForecast()
{
    if (bGameOver || bForecastFiled)
    {
        return;
    }

    ForecastPosition = GetPredictedStormPosition();
    ForecastErrorKm = FVector2D::Distance(ForecastPosition, StormPosition + StormDrift) / 100000.0f;
    bForecastFiled = true;
    const bool bAccurate = ForecastErrorKm <= 12.0f;
    if (bAccurate)
    {
        Cash += 45;
        Research += 1;
        SetMessage(TEXT("Good geometry. The plotted funnel agrees with the barometer. +$45, +1 research."));
    }
    else
    {
        Cash += 15;
        SetMessage(TEXT("Bearings diverge. Filed the best available estimate. +$15."));
    }
}

void ATornadoGameMode::SendWarning()
{
    if (bGameOver || bWarningSent)
    {
        return;
    }
    if (!bForecastFiled)
    {
        SetMessage(TEXT("No plotted fix. Triangulate the storm before using the telegraph."));
        return;
    }

    bWarningSent = true;
    const bool bThreat = IsStormThreatening(ForecastPosition, 18000000.0f);
    const bool bActualThreat = IsStormThreatening(StormPosition + StormDrift, 18000000.0f);
    if (bThreat == bActualThreat)
    {
        Cash += 55;
        Research += 1;
        SetMessage(TEXT("Warning received by three relay stations. Their crews are taking shelter. +$55, +1 research."));
    }
    else
    {
        Cash += 10;
        SetMessage(TEXT("The wire went through, but your warning window was poorly timed. +$10."));
    }
}

void ATornadoGameMode::FileReport()
{
    if (bGameOver || bReportFiled)
    {
        return;
    }
    if (!bForecastFiled)
    {
        SetMessage(TEXT("The typewriter needs a plotted fix first. Complete the triangulation."));
        return;
    }
    if (!bWindMeasured)
    {
        SetMessage(TEXT("The weather report needs an anemometer reading. Press C before typing."));
        return;
    }
    bReportFiled = true;
    ++ReportsFiled;
    Cash += 35;
    Research += ForecastErrorKm <= 12.0f ? 1 : 0;
    SetMessage(FString::Printf(
        TEXT("Carbon-copy report filed: %.0f mph, %.1f km forecast error. +$35."),
        MeasuredWindMph, ForecastErrorKm));
}

void ATornadoGameMode::UpgradeWalls()
{
    if (bGameOver)
    {
        return;
    }
    constexpr int32 Cost = 125;
    if (WallLevel >= 5 || Cash < Cost || Research < 1)
    {
        SetMessage(WallLevel >= 5 ? TEXT("The station is already at maximum reinforcement.")
                                  : TEXT("Wall bracing costs $125 and 1 research point."));
        return;
    }
    Cash -= Cost;
    --Research;
    ++WallLevel;
    StationIntegrity = FMath::Min(100.0f, StationIntegrity + 12.0f);
    UWorld* World = GetWorld();
    UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    UMaterialInterface* Material = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (!Material)
    {
        Material = LoadObject<UMaterialInterface>(
            nullptr, TEXT("/Engine/EngineMaterials/DefaultMaterial.DefaultMaterial"));
    }
    const float BraceY = -650.0f + (WallLevel - 1) * 300.0f;
    AddStationPiece(World, Cube, Material, FVector(1210.0f, BraceY, 280.0f),
        FVector(70.0f, 70.0f, 430.0f), FRotator::ZeroRotator, FLinearColor(0.16f, 0.2f, 0.2f));
    AddStationPiece(World, Cube, Material, FVector(1210.0f, BraceY + 180.0f, 280.0f),
        FVector(55.0f, 55.0f, 500.0f), FRotator(0.0f, 0.0f, 35.0f), FLinearColor(0.16f, 0.2f, 0.2f));
    SetMessage(FString::Printf(TEXT("New diagonal steel braces bolted to the walls. Reinforcement level %d."), WallLevel));
}

void ATornadoGameMode::UpgradeInstruments()
{
    if (bGameOver)
    {
        return;
    }
    constexpr int32 Cost = 160;
    if (InstrumentLevel >= 4 || Cash < Cost || Research < 1)
    {
        SetMessage(InstrumentLevel >= 4 ? TEXT("The instruments cannot be improved further.")
                                        : TEXT("A precision instrument kit costs $160 and 1 research point."));
        return;
    }
    Cash -= Cost;
    --Research;
    ++InstrumentLevel;
    SetMessage(FString::Printf(TEXT("Calibrated theodolite installed. Bearing error reduced (Mk %d)."), InstrumentLevel));
}

void ATornadoGameMode::PatchStation()
{
    if (bGameOver)
    {
        return;
    }
    constexpr int32 Cost = 30;
    if (Cash < Cost)
    {
        SetMessage(TEXT("Not enough cash for timber and nails. Patching costs $30."));
        return;
    }
    Cash -= Cost;
    const int32 PatchIndex = PatchedHoles;
    ++PatchedHoles;
    StationIntegrity = FMath::Min(100.0f, StationIntegrity + 5.0f);
    UWorld* World = GetWorld();
    UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    UMaterialInterface* Material = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (!Material)
    {
        Material = LoadObject<UMaterialInterface>(
            nullptr, TEXT("/Engine/EngineMaterials/DefaultMaterial.DefaultMaterial"));
    }
    const FVector PatchLocations[] = {
        FVector(1250.0f, 0.0f, 340.0f),
        FVector(-1210.0f, 620.0f, 340.0f),
        FVector(820.0f, -1010.0f, 340.0f),
        FVector(-820.0f, 1010.0f, 340.0f)
    };
    const FVector PatchSizes[] = {
        FVector(80.0f, 600.0f, 200.0f),
        FVector(80.0f, 420.0f, 200.0f),
        FVector(420.0f, 80.0f, 200.0f),
        FVector(420.0f, 80.0f, 200.0f)
    };
    AddStationPiece(World, Cube, Material, PatchLocations[PatchIndex % UE_ARRAY_COUNT(PatchLocations)],
        PatchSizes[PatchIndex % UE_ARRAY_COUNT(PatchSizes)], FRotator::ZeroRotator, FLinearColor(0.55f, 0.34f, 0.18f));
    SetMessage(TEXT("Plywood nailed over a breach. The station is sealed for now. +5% integrity."));
}

void ATornadoGameMode::EatMeal()
{
    if (bGameOver)
    {
        return;
    }
    constexpr int32 Cost = 10;
    if (Cash < Cost)
    {
        SetMessage(TEXT("The pantry is empty. A meal costs $10."));
        return;
    }
    if (Nourishment >= 95)
    {
        SetMessage(TEXT("You are already well fed."));
        return;
    }
    Cash -= Cost;
    Nourishment = FMath::Min(100, Nourishment + 55);
    SetMessage(TEXT("Beans, coffee, and a quiet minute by the radio. Nourishment restored."));
}

void ATornadoGameMode::ReadAnemometer()
{
    if (bGameOver)
    {
        return;
    }
    FRandomStream Random(Day * 1949 + InstrumentLevel * 97);
    const float Error = Random.FRandRange(-7.0f, 7.0f) / InstrumentLevel;
    MeasuredWindMph = FMath::Max(0.0f, WindSpeedMph + Error);
    bWindMeasured = true;
    SetMessage(FString::Printf(TEXT("Cup anemometer reading: %.0f mph. Enter it on the carbon-copy report."), MeasuredWindMph));
}

void ATornadoGameMode::SleepUntilMorning()
{
    if (bGameOver)
    {
        return;
    }
    ResolveShift();
    if (bGameOver && !bVictory)
    {
        return;
    }
    if (Day >= 74)
    {
        bGameOver = true;
        bVictory = true;
        StationIntegrity = FMath::Max(1.0f, StationIntegrity);
        SetMessage(TEXT("The tower is barely standing. Alex Feedman survives, and every relay station answers."));
        return;
    }
    ++Day;
    BeginShift();
}

void ATornadoGameMode::ResolveShift()
{
    const float DangerRadius = Day >= 74 ? 42000000.0f : 15000000.0f;
    if (IsStormThreatening(StormPosition, DangerRadius))
    {
        const float Damage = Day >= 74
            ? FMath::Max(55.0f, 95.0f - WallLevel * 7.0f - PatchedHoles * 3.0f)
            : FMath::Max(8.0f, 34.0f - WallLevel * 5.0f - PatchedHoles * 4.0f);
        StationIntegrity -= Damage;
        if (PatchedHoles > 0)
        {
            --PatchedHoles;
        }
        if (Day >= 74)
        {
            StationIntegrity = FMath::Max(1.0f, StationIntegrity);
            SetMessage(TEXT("The Great Cyclone tears through the tower. You brace the last door as the roof lifts away."));
        }
        else if (StationIntegrity <= 0.0f)
        {
            StationIntegrity = 0.0f;
            bGameOver = true;
            SetMessage(TEXT("The station buckles before dawn. Alex is lost to the storm."));
        }
        else
        {
            SetMessage(FString::Printf(TEXT("A tornado struck the station. Integrity -%.0f%%. Patch the breach before the next shift."), Damage));
        }
    }
    else
    {
        StationIntegrity = FMath::Min(100.0f, StationIntegrity + 3.0f);
        SetMessage(TEXT("A hard shift, but the funnel passed at a distance. The station holds."));
    }
    Nourishment = FMath::Max(0, Nourishment - 25);
    if (Nourishment == 0 && Day < 74 && !bGameOver)
    {
        StationIntegrity = FMath::Max(0.0f, StationIntegrity - 8.0f);
        SetMessage(TEXT("You skipped too many meals. Exhaustion takes its toll on the next shift."));
        if (StationIntegrity <= 0.0f)
        {
            bGameOver = true;
        }
    }
}
