// language: C++, file: Ch3ckmat3.hpp
// target: arm64e, XNU / IOKit, iOS 26–27, jailbroken

#pragma once
#include <IOKit/IOService.h>
#include <IOKit/IOUserClient.h>

class Ch3ckmat3 : public IOService
{
    OSDeclareDefaultStructors(Ch3ckmat3)

public:
    bool        init(OSDictionary* props = nullptr)     override;
    bool        start(IOService* provider)              override;
    void        stop(IOService* provider)               override;
    void        free()                                  override;

    IOReturn    registerCdev();
    void        unregisterCdev();

private:
    void*       m_cdev_node   = nullptr;   // devfs_device_t
    int         m_major       = -1;
};

class Ch3ckmat3Client : public IOUserClient
{
    OSDeclareDefaultStructors(Ch3ckmat3Client)

public:
    bool        initWithTask(task_t owningTask, void* security,
                             UInt32 type, OSDictionary* props) override;
    IOReturn    clientClose()                           override;
    IOReturn    externalMethod(uint32_t selector,
                               IOExternalMethodArguments* args,
                               IOExternalMethodDispatch* dispatch,
                               OSObject* target,
                               void* reference)        override;
private:
    Ch3ckmat3*  m_provider = nullptr;
};
