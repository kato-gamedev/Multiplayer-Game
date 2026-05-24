// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FindSessionsCallbackProxy.h"
#include "OnlineSessionSettings.h"
#include "Net/OnlineBlueprintCallProxyBase.h"
#include "QyFindSessionsProxy.generated.h"

UCLASS()
class LASTDROPGAME_API UQyFindSessionsProxy : public UOnlineBlueprintCallProxyBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true"), Category = "QyOnline")
	static UQyFindSessionsProxy* FindSessions(APlayerController *PlayerController, int MaxSearchResults, bool IsSearchPresence, bool IsSearchLobby);
	
	virtual void Activate() override;
	
	// DELEGATE
	
	UPROPERTY(BlueprintAssignable)
	FBlueprintFindSessionsResultDelegate OnSuccess;
	UPROPERTY(BlueprintAssignable)
	FBlueprintFindSessionsResultDelegate OnFailure;
	
	void OnFindCompleted(bool HasZeroError) const;
	
	// VARIABLE
	// The player controller that wanted to create the session
	UPROPERTY()
	APlayerController* PlayerController = nullptr;
	UPROPERTY()
	UWorld* World = nullptr;

	TSharedRef<FOnlineSessionSearch> LastSessionSearch = MakeShared<FOnlineSessionSearch>(FOnlineSessionSearch());
	int MaxSearchResults = 10;
	bool IsSearchPresence = false;
	bool IsSearchLobby = false;
	
	// FUNCTION
	//- For FBlueprintSessionResult
	UFUNCTION(BlueprintPure, Category = "QyOnline")
	static FString GetSessionName(const FBlueprintSessionResult& Result);
};
