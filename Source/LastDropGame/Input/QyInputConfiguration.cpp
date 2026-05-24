// Copyright Nguyen Van Khiet - All Rights Reserved.


#include "QyInputConfiguration.h"

UInputAction* UQyInputConfiguration::FindActionFromTag(const FGameplayTag& Tag)
{
	// Need a check if tag doesn't give any action here
	return *Configuration.Find(Tag);
}
