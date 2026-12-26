#include "TornadoPlayerController.h"

#include "TornadoGameMode.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/SOverlay.h"
#include "Widgets/SViewport.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Layout/SBorder.h"
#include "Styling/CoreStyle.h"

void ATornadoPlayerController::BeginPlay()
{
    Super::BeginPlay();
    bShowMouseCursor = false;
    SetInputMode(FInputModeGameOnly());

    if (GEngine && GEngine->GameViewport)
    {
        StatusPanel = SNew(SOverlay)
            + SOverlay::Slot()
            .HAlign(HAlign_Left)
            .VAlign(VAlign_Top)
            .Padding(FMargin(22.0f, 22.0f, 0.0f, 0.0f))
            [
                SNew(SBorder)
                .Padding(FMargin(20.0f, 16.0f))
                .BorderBackgroundColor(FLinearColor(0.025f, 0.045f, 0.055f, 0.91f))
                [
                    SNew(STextBlock)
                    .ColorAndOpacity(FLinearColor(0.88f, 0.84f, 0.72f))
                    .Font(FCoreStyle::GetDefaultFontStyle("Mono", 10))
                    .LineHeightPercentage(1.16f)
                    .Text_Lambda([this]()
                    {
                        if (const ATornadoGameMode* Mode = GetTornadoGameMode())
                        {
                            return FText::FromString(Mode->GetHUDText());
                        }
                        return FText::FromString(TEXT("ALEX FEEDMAN - ARIZONA TERRITORIAL WEATHER SERVICE"));
                    })
                ]
            ];
        GEngine->GameViewport->AddViewportWidgetContent(StatusPanel.ToSharedRef(), 10);
    }
}

void ATornadoPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    InputComponent->BindAction(TEXT("SelectMastOne"), IE_Pressed, this, &ATornadoPlayerController::SelectMastOne);
    InputComponent->BindAction(TEXT("SelectMastTwo"), IE_Pressed, this, &ATornadoPlayerController::SelectMastTwo);
    InputComponent->BindAction(TEXT("SelectMastThree"), IE_Pressed, this, &ATornadoPlayerController::SelectMastThree);
    InputComponent->BindAction(TEXT("BearingDown"), IE_Pressed, this, &ATornadoPlayerController::TurnBearingDown);
    InputComponent->BindAction(TEXT("BearingUp"), IE_Pressed, this, &ATornadoPlayerController::TurnBearingUp);
    InputComponent->BindAction(TEXT("Triangulate"), IE_Pressed, this, &ATornadoPlayerController::OnTriangulate);
    InputComponent->BindAction(TEXT("WarnStations"), IE_Pressed, this, &ATornadoPlayerController::OnWarnStations);
    InputComponent->BindAction(TEXT("FileReport"), IE_Pressed, this, &ATornadoPlayerController::OnFileReport);
    InputComponent->BindAction(TEXT("UpgradeWalls"), IE_Pressed, this, &ATornadoPlayerController::OnUpgradeWalls);
    InputComponent->BindAction(TEXT("UpgradeInstruments"), IE_Pressed, this, &ATornadoPlayerController::OnUpgradeInstruments);
    InputComponent->BindAction(TEXT("PatchStation"), IE_Pressed, this, &ATornadoPlayerController::OnPatchStation);
    InputComponent->BindAction(TEXT("EatMeal"), IE_Pressed, this, &ATornadoPlayerController::OnEatMeal);
    InputComponent->BindAction(TEXT("ReadAnemometer"), IE_Pressed, this, &ATornadoPlayerController::OnReadAnemometer);
    InputComponent->BindAction(TEXT("Sleep"), IE_Pressed, this, &ATornadoPlayerController::OnSleep);
}

ATornadoGameMode* ATornadoPlayerController::GetTornadoGameMode() const
{
    return GetWorld() ? GetWorld()->GetAuthGameMode<ATornadoGameMode>() : nullptr;
}

void ATornadoPlayerController::SelectMastOne() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->SelectStation(0); }
void ATornadoPlayerController::SelectMastTwo() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->SelectStation(1); }
void ATornadoPlayerController::SelectMastThree() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->SelectStation(2); }
void ATornadoPlayerController::TurnBearingDown() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->AdjustBearing(-1.0f); }
void ATornadoPlayerController::TurnBearingUp() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->AdjustBearing(1.0f); }
void ATornadoPlayerController::OnTriangulate() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->SubmitForecast(); }
void ATornadoPlayerController::OnWarnStations() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->SendWarning(); }
void ATornadoPlayerController::OnFileReport() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->FileReport(); }
void ATornadoPlayerController::OnUpgradeWalls() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->UpgradeWalls(); }
void ATornadoPlayerController::OnUpgradeInstruments() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->UpgradeInstruments(); }
void ATornadoPlayerController::OnPatchStation() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->PatchStation(); }
void ATornadoPlayerController::OnEatMeal() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->EatMeal(); }
void ATornadoPlayerController::OnReadAnemometer() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->ReadAnemometer(); }
void ATornadoPlayerController::OnSleep() { if (ATornadoGameMode* Mode = GetTornadoGameMode()) Mode->SleepUntilMorning(); }
