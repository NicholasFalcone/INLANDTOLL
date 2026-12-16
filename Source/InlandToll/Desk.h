#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AnomalyData.h"
#include "InspectionDayDataAsset.h"
#include "Desk.generated.h"

class UTabletComponent;
class UAnomalyData;
class UWidgetComponent;
class UChildActorComponent;
class ABaseInteractable;
class AInspectionManager;


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDailyInspectionLimitReached);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnErrorCountChanged, int32, NewErrorCount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMaxErrorsReached);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDailyInspectionCountChanged, int32, NewDailyInspectionCount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnNextDayLoaded, int32, NewDayNumber);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnomalySheetRemoved, int32, Score);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPoweron);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPrintButtonPressed);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGameEnded, int32, Errors);

UCLASS()
class INLANDTOLL_API ADesk : public AActor
{
    GENERATED_BODY()

public:
    ADesk();

private:
    const UAnomalyData* CurrentAnomalyDetails;
    
protected:
    virtual void BeginPlay() override;

public:

    UFUNCTION(BlueprintCallable, Category = "Desk Functions")
    const UAnomalyData* GetCurrentAnomalyDetails();

    UFUNCTION()
    void RestartGame();
    UFUNCTION()
    void SetupButtons();
    UFUNCTION()
    void OnPrintDetailsButtonPressed();
    UFUNCTION()
    void OnApproveButtonPressed();
    UFUNCTION()
    void OnRejectButtonPressed();

    UFUNCTION()
    void OnNewAnomalyButtonPressed();

    UFUNCTION()
    void OnInspectionEnded();

    UFUNCTION()
    void OnInspectionErrorIncreese();

    UFUNCTION()
    void UpdateTabletDetails(const UAnomalyData* NewAnomalyDetails);

    UFUNCTION()
    void DeliverAnomalySheet();

    UAnomalyData* GetInspectionDataForCurrentDay(int32 inspectionIndex);

    UFUNCTION()
    bool IsDayOver(int32 inspectionIndex) const;

    UFUNCTION(BlueprintCallable, Category = "Desk Functions")
	int32 GetInspectionToDailyReach() const{
        return InspectionDataArray.IsValidIndex(CurrentDayReach)
            ? InspectionDataArray[CurrentDayReach].InspectionData.Num()
            : 0;
    }

    UFUNCTION(BlueprintCallable, Category = "Desk Functions")
    int LoadNextDay();

    UFUNCTION(BlueprintCallable, Category = "Desk Functions")
    int32 CurrentDayReachGetter() const;



public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection Car Manager")
	TArray<FInspectionDayDataAsset> InspectionDataArray;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable")
    TObjectPtr<ABaseInteractable> NewAnomalyButtonComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable")
    TObjectPtr<ABaseInteractable> PrintDetailsButtonComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable")
    TObjectPtr<ABaseInteractable> ApproveButtonComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable")
    TObjectPtr<ABaseInteractable> RejectButtonComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable")
    TObjectPtr<UChildActorComponent> PowerUpButtonInteractable;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable")
    TObjectPtr<UChildActorComponent> PrintDetailsButtonInteractable;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable")
    TObjectPtr<UChildActorComponent> ApproveButtonInteractable;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interactable")
    TObjectPtr<UChildActorComponent> RejectButtonInteractable;

    // Monitor UI
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
    TObjectPtr<UWidgetComponent> LeftMonitor;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
    TObjectPtr<UWidgetComponent> RightMonitor;

	UPROPERTY(BlueprintAssignable, Category = "Custom Event")
	FOnPoweron OnPoweron;
    
	UPROPERTY(BlueprintAssignable, Category = "Custom Event")
    FOnDailyInspectionLimitReached OnDailyInspectionLimitReached;
    UPROPERTY(BlueprintAssignable, Category = "Custom Event")
    FOnErrorCountChanged OnErrorCountChanged;
    UPROPERTY(BlueprintAssignable, Category = "Custom Event")
    FOnMaxErrorsReached OnMaxErrorsReached;
    UPROPERTY(BlueprintAssignable, Category = "Custom Event")
    FOnDailyInspectionCountChanged OnDailyInspectionCountChanged;
    UPROPERTY(BlueprintAssignable, Category = "Custom Event")
    FOnNextDayLoaded OnNextDayLoaded;
    UPROPERTY(BlueprintAssignable, Category = "Custom Event")
    FOnAnomalySheetRemoved OnAnomalySheetRemoved;
    UPROPERTY(BlueprintAssignable, Category = "Custom Event")
    FOnPrintButtonPressed OnPrintButtonPressed;
    UPROPERTY(BlueprintAssignable, Category = "Custom Event")
    FOnGameEnded OnGameEnded;

public:
    // Helper function se vuoi accedere comodamente alla classe ABaseInteractable nel codice
    ABaseInteractable* GetApproveButton() const;
    ABaseInteractable* GetRejectButton() const;
    ABaseInteractable* GetPrintDetailsButton() const;
    ABaseInteractable* GetNewAnomalyButtonComponent() const;

    UTabletComponent* GetTabletInstance();


    AInspectionManager* InspectionManager;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Desk Functions")
	int32 MaxErrorsAllowed = 3;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Desk Functions")
	int32 CurrentErrors = 0;
    
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Desk Functions")
    int32 CurrentDayReach = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Desk Functions")
	int32 InspectionPassed = 0;


};