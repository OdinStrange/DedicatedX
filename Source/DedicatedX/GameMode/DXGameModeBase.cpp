// DXGameModeBase.cpp


#include "GameMode/DXGameModeBase.h"

#include "DedicatedX.h"

ADXGameModeBase::ADXGameModeBase()
{
	DX_LOG_NET(LogDXNet, Log, TEXT(""));
}

void ADXGameModeBase::PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
	DX_LOG_NET(LogDXNet, Log, TEXT("Begin"));

	Super::PreLogin(Options, Address, UniqueId, ErrorMessage);

	DX_LOG_NET(LogDXNet, Log, TEXT("End"));
}

APlayerController* ADXGameModeBase::Login(UPlayer* NewPlayer, ENetRole InRemoteRole, const FString& Portal, const FString& Options, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
	DX_LOG_NET(LogDXNet, Log, TEXT("Begin"));

	APlayerController* LoginPlayerController = Super::Login(NewPlayer, InRemoteRole, Portal, Options, UniqueId, ErrorMessage);

	DX_LOG_NET(LogDXNet, Log, TEXT("End"));

	return LoginPlayerController;
}

void ADXGameModeBase::PostLogin(APlayerController* NewPlayer)
{
	DX_LOG_NET(LogDXNet, Log, TEXT("Begin"));

	Super::PostLogin(NewPlayer);

	UNetDriver* ServerNetDriver = GetNetDriver();
	if (IsValid(ServerNetDriver) == true)
	{
		if (ServerNetDriver->ClientConnections.Num() == 0)
		{
			DX_LOG_NET(LogDXNet, Log, TEXT("There is no client connection."));
		}
		else
		{
			for (const auto& ClientConnection : ServerNetDriver->ClientConnections)
			{
				if (IsValid(ClientConnection) == true)
				{
					DX_LOG_NET(LogDXNet, Log, TEXT("Client Connection: %s"), *ClientConnection->GetName());
				}
			}
		}
	}
	else
	{
		DX_LOG_NET(LogDXNet, Log, TEXT("ServerNetDriver is invalid."));
	}

	DX_LOG_NET(LogDXNet, Log, TEXT("End"));
}

void ADXGameModeBase::StartPlay()
{
	DX_LOG_NET(LogDXNet, Log, TEXT("Begin"));

	Super::StartPlay();
		// GameMode::StartPlay() 함수가 호출 되지 않으면, 
		// 모든 액터의 BeginPlay() 함수도 호출 안됨. 따라서 캐릭터를 움직일 수 없어짐.
		// 출력 결과 확인 뒤에는 주석을 꼭 풀자. 

	DX_LOG_NET(LogDXNet, Log, TEXT("End"));
}
