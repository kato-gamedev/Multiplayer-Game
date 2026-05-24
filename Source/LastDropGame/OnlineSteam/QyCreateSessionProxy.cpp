// Fill out your copyright notice in the Description page of Project Settings.

#include "QyCreateSessionProxy.h"

#include "OnlineSessionSettings.h"
#include "OnlineSubsystemUtils.h"
#include "GlobalHeader/OnlineHeader.h"
#include "Interfaces/OnlineSessionInterface.h"

UQyCreateSessionProxy* UQyCreateSessionProxy::CreateSession(APlayerController* PlayerController, FName SessionName,
                                                            int PublicConnections)
{
	UQyCreateSessionProxy* Proxy = NewObject<UQyCreateSessionProxy>();
	Proxy->PlayerController = PlayerController;
	Proxy->World = PlayerController->GetWorld();
	Proxy->SessionName = SessionName;
	Proxy->NumPublicConnections = PublicConnections;
	return Proxy;
}

void UQyCreateSessionProxy::Activate()
{
	const IOnlineSubsystem* OnlineSubsystem = Online::GetSubsystem(World);
	if (!OnlineSubsystem)
	{
		OnFailure.Broadcast();
		return;
	}
	
	IOnlineSession* SessionInterface = OnlineSubsystem->GetSessionInterface().Get();
	if (!SessionInterface)
	{
		OnFailure.Broadcast();
		return;
	}

	FOnlineSessionSettings SessionSettings = FOnlineSessionSettings();
	SessionSettings.NumPublicConnections = NumPublicConnections;
	SessionSettings.bShouldAdvertise = true;
	SessionSettings.bAllowJoinInProgress = true;
	SessionSettings.bIsLANMatch = false;
	SessionSettings.bIsDedicated = false;
	SessionSettings.bAllowInvites = true;
	SessionSettings.bAllowJoinViaPresence = true;
	SessionSettings.bAllowJoinViaPresenceFriendsOnly = true;
	// For Steam
	SessionSettings.bUsesPresence = true;
	SessionSettings.bUseLobbiesIfAvailable = true;
	
	SessionInterface->OnCreateSessionCompleteDelegates.AddUObject(this, &UQyCreateSessionProxy::OnCreateCompleted);
	SessionInterface->CreateSession(*OnlineHeader::GetPlayerID(PlayerController), SessionName, SessionSettings);
}

void UQyCreateSessionProxy::OnCreateCompleted(FName InSessionName, bool HasZeroError) const
{
	IOnlineSession* SessionInterface = Online::GetSubsystem(World)->GetSessionInterface().Get();
	
	if (!HasZeroError)
	{
		OnFailure.Broadcast();
		return;
	}
	
	SessionInterface->OnCreateSessionCompleteDelegates.Clear();
	SessionInterface->OnStartSessionCompleteDelegates.AddUObject(this, &UQyCreateSessionProxy::OnStartCompleted);
	SessionInterface->StartSession(SessionName);
}

void UQyCreateSessionProxy::OnStartCompleted(FName InSessionName, bool HasZeroError) const
{
	IOnlineSession* SessionInterface = Online::GetSubsystem(World)->GetSessionInterface().Get();
	
	if (!HasZeroError)
	{
		OnFailure.Broadcast();
		return;
	}
	
	SessionInterface->OnStartSessionCompleteDelegates.Clear();
	OnSuccess.Broadcast();
}