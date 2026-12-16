#include "Desk.h"
#include "Components/ChildActorComponent.h"
#include "Components/WidgetComponent.h"
#include "DialogueManagerSubsystem.h"
#include "ST_DialogueLine.h"
#include "BaseInteractable.h"
#include "InspectionDayDataAsset.h"
#include "Tools/TabletComponent.h"
#include "Kismet/GameplayStatics.h"
#include "InspectionManager.h"
#include "Variant_Horror/HorrorCharacter.h"

ADesk::ADesk()
{
    PrimaryActorTick.bCanEverTick = false;

    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

    PowerUpButtonInteractable = CreateDefaultSubobject<UChildActorComponent>(TEXT("PowerUpButtonInteractable"));
    PowerUpButtonInteractable->SetupAttachment(RootComponent);

    PrintDetailsButtonInteractable = CreateDefaultSubobject<UChildActorComponent>(TEXT("PrintDetailsButtonInteractable"));
    PrintDetailsButtonInteractable->SetupAttachment(RootComponent);

    ApproveButtonInteractable = CreateDefaultSubobject<UChildActorComponent>(TEXT("ApproveButtonInteractable"));
    ApproveButtonInteractable->SetupAttachment(RootComponent);

    RejectButtonInteractable = CreateDefaultSubobject<UChildActorComponent>(TEXT("RejectButtonInteractable"));
    RejectButtonInteractable->SetupAttachment(RootComponent);

    // --- MONITORS (Widget Components) ---
    LeftMonitor = CreateDefaultSubobject<UWidgetComponent>(TEXT("LeftMonitor"));
    LeftMonitor->SetupAttachment(RootComponent);

    RightMonitor = CreateDefaultSubobject<UWidgetComponent>(TEXT("RightMonitor"));
    RightMonitor->SetupAttachment(RootComponent);
}

void ADesk::BeginPlay()
{
    Super::BeginPlay();
    InspectionManager = Cast<AInspectionManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AInspectionManager::StaticClass()));
    if (InspectionManager)
    {
        InspectionManager->OnInspectionEnded.AddDynamic(this, &ADesk::OnInspectionEnded);
        InspectionManager->OnInspectionError.AddDynamic(this, &ADesk::OnInspectionErrorIncreese);
        InspectionManager->OnAnomalyDetailsChange.AddDynamic(this, &ADesk::UpdateTabletDetails);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Desk could not find an InspectionManager."));
    }

    NewAnomalyButtonComponent = GetNewAnomalyButtonComponent();
    PrintDetailsButtonComponent = GetPrintDetailsButton();
    ApproveButtonComponent = GetApproveButton();
    RejectButtonComponent = GetRejectButton();

    SetupButtons();
}

void ADesk::SetupButtons()
{
    if (ABaseInteractable* ApproveButton = GetApproveButton())
    {
        ApproveButton->OnInteractDelegate.AddDynamic(this, &ADesk::OnApproveButtonPressed);
    }
    else{
        UE_LOG(LogTemp, Error, TEXT("Approve button component is not set up correctly."));
    }

    if (ABaseInteractable* RejectButton = GetRejectButton())
    {
        RejectButton->OnInteractDelegate.AddDynamic(this, &ADesk::OnRejectButtonPressed);
    }
    else{
        UE_LOG(LogTemp, Error, TEXT("Reject button component is not set up correctly."));
    }

    if (ABaseInteractable* PrintDetailsButton = GetPrintDetailsButton())
    {
        PrintDetailsButton->OnInteractDelegate.AddDynamic(this, &ADesk::OnPrintDetailsButtonPressed);
    }
    else{
        UE_LOG(LogTemp, Error, TEXT("Print Details button component is not set up correctly."));
    }
    
    if (ABaseInteractable* NewAnomalyButton = GetNewAnomalyButtonComponent())
    {
        NewAnomalyButton->OnInteractDelegate.AddDynamic(this, &ADesk::OnNewAnomalyButtonPressed);
    }
    else{
        UE_LOG(LogTemp, Error, TEXT("New Anomaly button component is not set up correctly."));
    }

    if (ABaseInteractable* Button = GetPrintDetailsButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetApproveButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetRejectButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetNewAnomalyButtonComponent())
    {
        Button->bIsInteractable = true;
    }

}

void ADesk::OnNewAnomalyButtonPressed()
{
    if (!InspectionManager)
    {
        UE_LOG(LogTemp, Error, TEXT("Cannot start an inspection because InspectionManager is unavailable."));
        return;
    }
    if (!GetTabletInstance())
    {
        UE_LOG(LogTemp, Error, TEXT("Tablet instance is unavailable."));
        return;
    }

    OnPoweron.Broadcast();

    InspectionManager->SpawnNextAnomaly();
    if (!InspectionManager->CurrentInspectionPayload)
    {
        return;
    }

    InspectionPassed++;
    OnDailyInspectionCountChanged.Broadcast(InspectionPassed);

    if (ABaseInteractable* Button = GetPrintDetailsButton())
    {
        Button->ChangeInteractablePromptText(FText::FromString("Print"));
        Button->bIsInteractable = true;
    }
    if (ABaseInteractable* Button = GetApproveButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetRejectButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetNewAnomalyButtonComponent())
    {
        Button->bIsInteractable = false;
    }
}

void ADesk::OnPrintDetailsButtonPressed()
{

    UTabletComponent* Tablet = GetTabletInstance();
    if (!Tablet)
    {
        UE_LOG(LogTemp, Error, TEXT("Cannot print inspection details because the tablet is unavailable."));
        return;
    }

    if(Tablet->HasSheet())
    {
        UE_LOG(LogTemp, Log, TEXT("Tablet has a sheet."));
        if(Tablet->CanBeDelivered())
        {
            UE_LOG(LogTemp, Log, TEXT("Delivering anomaly sheet."));
            DeliverAnomalySheet();
            if (ABaseInteractable* Button = GetPrintDetailsButton())
            {
                Button->bIsInteractable = false;
            }
            if (ABaseInteractable* Button = GetApproveButton())
            {
                Button->bIsInteractable = true;
            }
            if (ABaseInteractable* Button = GetRejectButton())
            {
                Button->bIsInteractable = true;
            }
            if (ABaseInteractable* Button = GetNewAnomalyButtonComponent())
            {
                Button->bIsInteractable = false;
            }
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Cannot deliver anomaly sheet. Tablet cannot be delivered."));

            			// Trigger dialogue associated with this anomaly comming up for inspection
			if (UDialogueManagerSubsystem* DialogueSubsystem = GetGameInstance()->GetSubsystem<UDialogueManagerSubsystem>())
			{
                FST_DialogueLine CurrentDialogueLine = FST_DialogueLine();
                CurrentDialogueLine.SpeakerName = "Player";
                CurrentDialogueLine.DialogueText = "Cannot deliver anomaly sheet. You must complete the inspection first.";
				DialogueSubsystem->PlayDialogue(CurrentDialogueLine);
			}
        }
    }
    else
    {
        if (!CurrentAnomalyDetails)
        {
            UE_LOG(LogTemp, Warning, TEXT("Cannot print inspection details because no anomaly is active."));
            return;
        }
        if (!Tablet->UpdateAnomaly(CurrentAnomalyDetails))
        {
            return;
        }
        OnPrintButtonPressed.Broadcast();
        if (ABaseInteractable* Button = GetPrintDetailsButton())
        {
            Button->bIsInteractable = true;
            Button->ChangeInteractablePromptText(FText::FromString("Submit"));
        }
        if (ABaseInteractable* Button = GetApproveButton())
        {
            Button->bIsInteractable = false;
        }
        if (ABaseInteractable* Button = GetRejectButton())
        {
            Button->bIsInteractable = false;
        }
        if (ABaseInteractable* Button = GetNewAnomalyButtonComponent())
        {
            Button->bIsInteractable = false;
        }
    }
}

const UAnomalyData* ADesk::GetCurrentAnomalyDetails()
{
    return CurrentAnomalyDetails;
}

void ADesk::OnApproveButtonPressed()
{
    if (!InspectionManager)
    {
        UE_LOG(LogTemp, Error, TEXT("Cannot approve inspection because InspectionManager is unavailable."));
        return;
    }

    InspectionManager->PassCurrentInspectionDataToAnomaly();
    if (ABaseInteractable* Button = GetPrintDetailsButton())
    {
        Button->ChangeInteractablePromptText(FText::FromString("Print"));
        Button->bIsInteractable = true;
    }
    if (ABaseInteractable* Button = GetApproveButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetRejectButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetNewAnomalyButtonComponent())
    {
        Button->bIsInteractable = false;
    }
}

void ADesk::OnRejectButtonPressed()
{
    if (!InspectionManager)
    {
        UE_LOG(LogTemp, Error, TEXT("Cannot reject inspection because InspectionManager is unavailable."));
        return;
    }

    InspectionManager->RejectCurrentInspectedAnomaly();
    if (ABaseInteractable* Button = GetPrintDetailsButton())
    {
        Button->ChangeInteractablePromptText(FText::FromString("Print"));
        Button->bIsInteractable = true;
    }
    if (ABaseInteractable* Button = GetApproveButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetRejectButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetNewAnomalyButtonComponent())
    {
        Button->bIsInteractable = false;
    }
}



void ADesk::DeliverAnomalySheet()
{
    if(GetTabletInstance())
    {
        /// Trigger event for anomaly sheet removal
        OnAnomalySheetRemoved.Broadcast(GetTabletInstance()->GetSheetScore());
        UE_LOG(LogTemp, Log, TEXT("Removed anomaly sheet from the tablet."));
        GetTabletInstance()->RemoveSheet();
    }
}

void ADesk::UpdateTabletDetails(const UAnomalyData* NewAnomalyDetails)
{
    // Implement the logic to update the tablet details based on the new anomaly details
    if (GetTabletInstance())
    {
        UE_LOG(LogTemp, Log, TEXT("Updating tablet details with new anomaly data."));
        CurrentAnomalyDetails = NewAnomalyDetails;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Tablet instance is not valid."));
    }
}

void ADesk::OnInspectionEnded()
{
    InspectionPassed++;
}

int ADesk::LoadNextDay()
{
    CurrentDayReach += 1;
    CurrentErrors = 0;
    InspectionPassed = 0;
    OnDailyInspectionCountChanged.Broadcast(InspectionPassed);
    OnErrorCountChanged.Broadcast(CurrentErrors);
    if (InspectionManager)
    {
        InspectionManager->RestartGame();
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Cannot restart inspection day because InspectionManager is unavailable."));
    }

    if (ABaseInteractable* Button = GetPrintDetailsButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetApproveButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetRejectButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetNewAnomalyButtonComponent())
    {
        Button->bIsInteractable = true;
    }
    OnNextDayLoaded.Broadcast(CurrentDayReach + 1);
    return CurrentDayReach;
}

void ADesk::OnInspectionErrorIncreese()
{
    CurrentErrors++;
    OnErrorCountChanged.Broadcast(CurrentErrors);

    if(CurrentErrors < MaxErrorsAllowed)
    {
        UE_LOG(LogTemp, Warning, TEXT("Current errors: %d"), CurrentErrors);
        /// Update ui on left panel
    }
    else
    {
        OnMaxErrorsReached.Broadcast();
    }
}

void ADesk::RestartGame()
{
    InspectionPassed = 0;
    CurrentErrors = 0;
    OnDailyInspectionCountChanged.Broadcast(InspectionPassed);
    OnErrorCountChanged.Broadcast(CurrentErrors);
    if (ABaseInteractable* Button = GetNewAnomalyButtonComponent())
    {
        Button->bIsInteractable = true;
    }
    if (ABaseInteractable* Button = GetPrintDetailsButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetApproveButton())
    {
        Button->bIsInteractable = false;
    }
    if (ABaseInteractable* Button = GetRejectButton())
    {
        Button->bIsInteractable = false;
    }
    if (AHorrorCharacter* Player = Cast<AHorrorCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
    {
        Player->Revive();
    }
    if (InspectionManager)
    {
        InspectionManager->RestartGame();
    }
}

UAnomalyData* ADesk::GetInspectionDataForCurrentDay(int32 inspectionIndex)
{
    if (InspectionDataArray.IsValidIndex(CurrentDayReach))
    {
        return InspectionDataArray[CurrentDayReach].InspectionData.IsValidIndex(inspectionIndex) ? InspectionDataArray[CurrentDayReach].InspectionData[inspectionIndex] : nullptr;
    }
    return nullptr;
}

bool ADesk::IsDayOver(int32 inspectionIndex) const
{

    UE_LOG(LogTemp, Log, TEXT("Checking if day is over: CurrentDayReach = %d, InspectionDataArray.Num() = %d"), CurrentDayReach + 1, InspectionDataArray.Num());
 
    bool isEnded = (InspectionDataArray.IsValidIndex(CurrentDayReach) && inspectionIndex >= InspectionDataArray[CurrentDayReach].InspectionData.Num());

    if(isEnded)
    {
        bool gameEnded = CurrentDayReach + 1 >= InspectionDataArray.Num();
        if (gameEnded)
        {
            UE_LOG(LogTemp, Warning, TEXT("Game ended: CurrentDayReach = %d"), CurrentDayReach);
            OnGameEnded.Broadcast(CurrentErrors);
            return true;
        }

        if (UDialogueManagerSubsystem* DialogueSubsystem = GetGameInstance()->GetSubsystem<UDialogueManagerSubsystem>())
        {
            FST_DialogueLine CurrentDialogueLine = FST_DialogueLine();
            CurrentDialogueLine.SpeakerName = "Boss";
            CurrentDialogueLine.DialogueText = "It's time to go sleep.";
            DialogueSubsystem->PlayDialogue(CurrentDialogueLine);
        }
        if (ABaseInteractable* Button = GetPrintDetailsButton())
        {
            Button->bIsInteractable = false;
        }
        if (ABaseInteractable* Button = GetApproveButton())
        {
            Button->bIsInteractable = false;
        }
        if (ABaseInteractable* Button = GetRejectButton())
        {
            Button->bIsInteractable = false;
        }
        if (ABaseInteractable* Button = GetNewAnomalyButtonComponent())
        {
            Button->bIsInteractable = false;
        }
        OnDailyInspectionLimitReached.Broadcast();
    }
    else{
        OnDailyInspectionCountChanged.Broadcast(InspectionPassed);
    }

    return isEnded;
}

#pragma region HelperFunctions
// Funzioni helper per ottenere l'istanza ABaseInteractable effettiva
ABaseInteractable* ADesk::GetNewAnomalyButtonComponent() const
{
    ABaseInteractable* Button = PowerUpButtonInteractable ? Cast<ABaseInteractable>(PowerUpButtonInteractable->GetChildActor()) : nullptr;
    if (!Button)
    {
        UE_LOG(LogTemp, Error, TEXT("%s must have a Child Actor Class derived from ABaseInteractable."),
            *GetNameSafe(PowerUpButtonInteractable));
    }
    return Button;
}

ABaseInteractable* ADesk::GetApproveButton() const
{
    ABaseInteractable* Button = ApproveButtonInteractable ? Cast<ABaseInteractable>(ApproveButtonInteractable->GetChildActor()) : nullptr;
    if (!Button)
    {
        UE_LOG(LogTemp, Error, TEXT("%s must have a Child Actor Class derived from ABaseInteractable."),
            *GetNameSafe(ApproveButtonInteractable));
    }
    return Button;
}

ABaseInteractable* ADesk::GetRejectButton() const
{
    ABaseInteractable* Button = RejectButtonInteractable ? Cast<ABaseInteractable>(RejectButtonInteractable->GetChildActor()) : nullptr;
    if (!Button)
    {
        UE_LOG(LogTemp, Error, TEXT("%s must have a Child Actor Class derived from ABaseInteractable."),
            *GetNameSafe(RejectButtonInteractable));
    }
    return Button;
}

ABaseInteractable* ADesk::GetPrintDetailsButton() const
{
    ABaseInteractable* Button = PrintDetailsButtonInteractable ? Cast<ABaseInteractable>(PrintDetailsButtonInteractable->GetChildActor()) : nullptr;
    if (!Button)
    {
        UE_LOG(LogTemp, Error, TEXT("%s must have a Child Actor Class derived from ABaseInteractable."),
            *GetNameSafe(PrintDetailsButtonInteractable));
    }
    return Button;
}

UTabletComponent* ADesk::GetTabletInstance()
{
    AHorrorCharacter* Player = Cast<AHorrorCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    return Player ? Player->MyTablet : nullptr;
}

int32 ADesk::CurrentDayReachGetter() const
{
    return CurrentDayReach;
}

#pragma endregion
