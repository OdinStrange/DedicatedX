// DXBox.cpp


#include "DXBox.h"

#include "DedicatedX.h"
#include "Net/UnrealNetwork.h"


ADXBox::ADXBox()
	: ServerRotationYaw(0.0f)
	, RotationSpeed(30.0f)
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(SceneRoot);
	Mesh->SetRelativeLocation(FVector(-50.f, -50.f, 50.f));
}

void ADXBox::BeginPlay()
{
	Super::BeginPlay();

	DX_LOG_ROLE(LogDXNet, Log, TEXT(""));
}

void ADXBox::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, ServerRotationYaw);
}

void ADXBox::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (HasAuthority() == true)
	{
		AddActorLocalRotation(FRotator(0.f, RotationSpeed * DeltaSeconds, 0.f));
		ServerRotationYaw = RootComponent->GetComponentRotation().Yaw;
	}
	else
	{
		//SetActorRotation(FRotator(0.f, ServerRotationYaw, 0.f));
	}
}

void ADXBox::OnRep_ServerRotationYaw()
{
	DX_LOG_NET(LogDXNet, Log, TEXT("OnRep_ServerRotationYaw(): %f"), ServerRotationYaw);

	SetActorRotation(FRotator(0.f, ServerRotationYaw, 0.f));
	// 지금은 큰 차이 없긴함. Tick() 함수에서 매 틱 마다 ServerRotationYaw 값이 수정되기 때문.
	// 하지만 추후에 매 틱마다 수정하지 않거나, 레플리케이션 주기를 낮춘다면 상당한 효과를 거둘 수 있음.
}
