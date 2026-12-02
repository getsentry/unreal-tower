// Copyright (c) 2026 Sentry. All Rights Reserved.

#include "SentryTowerBeforeLogHandler.h"

#include "Misc/ScopeLock.h"
#include "SentryLog.h"

USentryLog* USentryTowerBeforeLogHandler::HandleBeforeLog_Implementation(USentryLog* LogData)
{
	const uint32 MessageHash = GetTypeHash(LogData->GetBody());

	{
		FScopeLock ScopeLock(&OccurrenceCountsLock);

		int64* OccurrenceCount = OccurrenceCounts.Find(MessageHash);
		if (!OccurrenceCount && OccurrenceCounts.Num() < MaxTrackedMessages)
		{
			OccurrenceCount = &OccurrenceCounts.Add(MessageHash, 0);
		}

		if (OccurrenceCount)
		{
			const int64 Occurrence = ++(*OccurrenceCount);
			if (Occurrence > RepeatsSentInFull && (Occurrence - RepeatsSentInFull) % RepeatSampleInterval != 0)
			{
				// Returning nullptr drops the log.
				return nullptr;
			}
		}
	}

	return Super::HandleBeforeLog_Implementation(LogData);
}
