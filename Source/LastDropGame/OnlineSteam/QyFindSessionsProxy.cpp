// Fill out your copyright notice in the Description page of Project Settings.

#include "QyFindSessionsProxy.h"

#include "OnlineSubsystemUtils.h"
#include "GlobalHeader/OnlineHeader.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "Online/OnlineSessionNames.h"

UQyFindSessionsProxy* UQyFindSessionsProxy::FindSessions(APlayerController* PlayerController, int MaxSearchResults,
	bool IsSearchPresence, bool IsSearchLobby)
{
	UQyFindSessionsProxy* Proxy = NewObject<UQyFindSessionsProxy>();
	Proxy->PlayerController = PlayerController;
	Proxy->World = PlayerController->GetWorld();
	Proxy->MaxSearchResults = MaxSearchResults;
	Proxy->IsSearchPresence = IsSearchPresence;
	Proxy->IsSearchLobby = IsSearchLobby;
	return Proxy;
}

void UQyFindSessionsProxy::Activate()
{
	Super::Activate();

	const IOnlineSubsystem* OnlineSubsystem = Online::GetSubsystem(World);
	if (!OnlineSubsystem)
	{
		OnFailure.Broadcast(TArray<FBlueprintSessionResult>());
		return;
	}
	
	IOnlineSession* SessionInterface = OnlineSubsystem->GetSessionInterface().Get();
	if (!SessionInterface)
	{
		OnFailure.Broadcast(TArray<FBlueprintSessionResult>());
		return;
	}
	
	LastSessionSearch->MaxSearchResults = MaxSearchResults;
	LastSessionSearch->bIsLanQuery = false;
	if (IsSearchPresence)
		LastSessionSearch->QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);
	if (IsSearchLobby)
		LastSessionSearch->QuerySettings.Set(SEARCH_LOBBIES, true, EOnlineComparisonOp::Equals);

	SessionInterface->OnFindSessionsCompleteDelegates.AddUObject(this, &ThisClass::OnFindCompleted);
	SessionInterface->FindSessions(*OnlineHeader::GetPlayerID(PlayerController), LastSessionSearch);
}

void UQyFindSessionsProxy::OnFindCompleted(bool HasZeroError) const
{
	IOnlineSession* SessionInterface = Online::GetSubsystem(World)->GetSessionInterface().Get();
	SessionInterface->OnFindSessionsCompleteDelegates.Clear(); 
	
	if (!HasZeroError)
	{
		OnFailure.Broadcast(TArray<FBlueprintSessionResult>());
		return;
	}

	TArray<FBlueprintSessionResult> SessionSearchResults;
	for (const FOnlineSessionSearchResult& SearchResult : LastSessionSearch->SearchResults)
	{
		SessionSearchResults.Emplace(FBlueprintSessionResult(SearchResult));
	}
	OnSuccess.Broadcast(SessionSearchResults);
}

// Static cast failed, don't use
FString UQyFindSessionsProxy::GetSessionName(const FBlueprintSessionResult& Result)
{
	FString SessionName = FString("");
	
	const FNamedOnlineSession* NamedOnlineSession = static_cast<const FNamedOnlineSession*>(&Result.OnlineResult.Session);
	if (NamedOnlineSession)
		if(NamedOnlineSession->SessionName != FName())
			SessionName = NamedOnlineSession->SessionName.ToString();

	if (SessionName == FString(""))
		SessionName = NamedOnlineSession->OwningUserName;

	if (SessionName == FString(""))
		SessionName = FString("None");
	
	return SessionName;
}
