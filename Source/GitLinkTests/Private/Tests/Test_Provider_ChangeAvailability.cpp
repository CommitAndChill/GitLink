#include "GitLink/GitLink_Provider.h"

#include <Misc/AutomationTest.h>
#include <Misc/EngineVersionComparison.h>

#include <type_traits>

#if WITH_DEV_AUTOMATION_TESTS && !UE_VERSION_OLDER_THAN(5, 8, 0)

static_assert(!std::is_abstract_v<FGitLink_Provider>,
	"GitLink must implement the current source-control provider contract");

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FGitLinkTests_Provider_DisconnectedChangeAvailability,
	"GitLink.Provider.ChangeAvailability.DisconnectedIsUnknown",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FGitLinkTests_Provider_DisconnectedChangeAvailability::RunTest(const FString& /*Parameters*/)
{
	FGitLink_Provider Provider;
	const ISourceControlProvider& SourceControl = Provider;

	TestFalse(TEXT("Fresh provider is disconnected"), SourceControl.IsAvailable());
	TestFalse(TEXT("Disconnected check-in availability stays unknown"), SourceControl.HasChangesToCheckIn().IsSet());
	TestFalse(TEXT("Untracked incoming divergence stays unknown"), SourceControl.HasChangesToSync().IsSet());
	TestFalse(TEXT("GitLink advertises full revert before delete"), SourceControl.UsesSoftRevertOnDelete());

	return true;
}

#endif
