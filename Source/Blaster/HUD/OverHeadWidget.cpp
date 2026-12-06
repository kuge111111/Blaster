// Fill out your copyright notice in the Description page of Project Settings.


#include "OverHeadWidget.h"

#include "Components/TextBlock.h"

void UOverHeadWidget::OnLevelRemovedFromWorld(ULevel* InLevel, UWorld* InWorld)
{
	RemoveFromParent();
	Super::OnLevelRemovedFromWorld(InLevel, InWorld);

}

void UOverHeadWidget::SetDisplayText(FString TextToDisplay)
{
	if (DisplayText)
	{
		DisplayText->SetText(FText::FromString(TextToDisplay));
	}

}

void UOverHeadWidget::ShowPlayerNetRole(APawn* InPawn)
{
	if(!IsValid(InPawn))
	{
		return;
	}

	ENetRole RemoteRole = InPawn->GetRemoteRole();
	FString Role;
	switch (RemoteRole)
	{
	case ROLE_Authority:
		Role = TEXT("Authority");
		break;
	case ROLE_AutonomousProxy:
		Role = TEXT("AutonomousProxy");
		break;
	case ROLE_SimulatedProxy:
		Role = TEXT("SimulatedProxy");
		break;
	case ROLE_None:
		Role = TEXT("None");
		break;
	}
	FString RemoteRoleString = FString::Printf(TEXT("Remote Role : %s"), *Role);
	SetDisplayText(RemoteRoleString);

}

