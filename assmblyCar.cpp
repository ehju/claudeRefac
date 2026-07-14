#ifdef _DEBUG

#include "gmock/gmock.h"

int main()
{
    testing::InitGoogleMock();
    return RUN_ALL_TESTS();
}

#else

#include "AssemblyWizard.h"

int main()
{
    AssemblyWizard wizard;
    return wizard.run();
}

#endif
