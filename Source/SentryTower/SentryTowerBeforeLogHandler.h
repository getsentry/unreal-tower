// Copyright (c) 2026 Sentry. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "HAL/CriticalSection.h"
#include "SentryBeforeLogHandler.h"

#include "SentryTowerBeforeLogHandler.generated.h"

/**
 * Samples log messages that repeat many times in one session.
 * Some engine warnings are written every frame. Without sampling, one of them can
 * send hundreds of thousands of identical logs in a single session.
 */
UCLASS()
class SENTRYTOWER_API USentryTowerBeforeLogHandler : public USentryBeforeLogHandler
{
	GENERATED_BODY()

public:
	virtual USentryLog* HandleBeforeLog_Implementation(USentryLog* LogData) override;

private:
	/** The first occurrences of a message that are always sent. */
	static constexpr int64 RepeatsSentInFull = 100;

	/** After RepeatsSentInFull, send one of every N occurrences of the same message. */
	static constexpr int64 RepeatSampleInterval = 20;

	/** The maximum number of different messages to count. After this, new messages are not sampled. */
	static constexpr int32 MaxTrackedMessages = 4096;

	/** Logs can come from any thread. */
	FCriticalSection OccurrenceCountsLock;

	/** Message body hash -> number of occurrences in this session. */
	TMap<uint32, int64> OccurrenceCounts;
};
