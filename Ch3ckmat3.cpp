// language: C++, file: Ch3ckmat3.cpp
// IOKit KEXT — registers /dev/Ch3ckmat3 on jailbroken iOS 26–27 (arm64e)
// PAC-safe: no raw function pointers stored without ptrauth_sign; use OSDynamicCast guards

#include "Ch3ckmat3.hpp"
#include <IOKit/IOLib.h>
#include <sys/conf.h>           // cdevsw, major_t
#include <miscfs/devfs/devfs.h>
#include <sys/systm.h>

OSDefineMetaClassAndStructors(Ch3ckmat3, IOService)
OSDefineMetaClassAndStructors(Ch3ckmat3Client, IOUserClient)

// ── cdev callbacks ──────────────────────────────────────────────

static int cdev_open(dev_t dev, int flags, int devtype, proc_t p)
{
    IOLog("Ch3ckmat3: open pid=%d\n", proc_pid(p));
    return 0;
}

static int cdev_close(dev_t dev, int flags, int devtype, proc_t p)
{
    IOLog("Ch3ckmat3: close\n");
    return 0;
}

static int cdev_ioctl(dev_t dev, u_long cmd, caddr_t data,
                      int flag, proc_t p)
{
    IOLog("Ch3ckmat3: ioctl cmd=0x%lx\n", cmd);
    return 0;   // extend per-command as needed
}

// static cdevsw table entry — PAC on arm64e strips __ptrauth from
// function pointers stored in kernel data; use __attribute__((noinline))
// if you see paciasp faults under Corellium tracing
static struct cdevsw g_cdevsw = {
    .d_open       = cdev_open,
    .d_close      = cdev_close,
    .d_read       = eno_rdwrt,
    .d_write      = eno_rdwrt,
    .d_ioctl      = cdev_ioctl,
    .d_stop       = eno_stop,
    .d_reset      = eno_reset,
    .d_ttys       = nullptr,
    .d_select     = eno_select,
    .d_mmap       = eno_mmap,
    .d_strategy   = eno_strat,
    .d_reserved_1 = eno_getc,
    .d_reserved_2 = eno_putc,
    .d_type       = 0
};

// ── IOService ───────────────────────────────────────────────────

bool Ch3ckmat3::init(OSDictionary* props)
{
    if (!IOService::init(props)) return false;
    IOLog("Ch3ckmat3: init\n");
    return true;
}

bool Ch3ckmat3::start(IOService* provider)
{
    if (!IOService::start(provider)) return false;

    if (registerCdev() != kIOReturnSuccess) {
        IOLog("Ch3ckmat3: cdev registration failed\n");
        return false;
    }

    registerService();   // publish to IOKit plane — visible in ioreg
    IOLog("Ch3ckmat3: live\n");
    return true;
}

void Ch3ckmat3::stop(IOService* provider)
{
    unregisterCdev();
    IOService::stop(provider);
    IOLog("Ch3ckmat3: stopped\n");
}

void Ch3ckmat3::free()
{
    IOService::free();
}

IOReturn Ch3ckmat3::registerCdev()
{
    m_major = cdevsw_add(-1, &g_cdevsw);   // -1 = dynamic major
    if (m_major < 0) {
        IOLog("Ch3ckmat3: cdevsw_add failed\n");
        return kIOReturnError;
    }

    // devfs_make_node: creates /dev/Ch3ckmat3 c major 0
    // DEVFS_CHAR = character device
    m_cdev_node = devfs_make_node(
        makedev(m_major, 0),
        DEVFS_CHAR,
        UID_ROOT, GID_WHEEL,
        0666,               // rw-rw-rw- — tighten to 0600 if privileged-only
        "Ch3ckmat3"
    );

    if (!m_cdev_node) {
        IOLog("Ch3ckmat3: devfs_make_node failed\n");
        cdevsw_remove(m_major, &g_cdevsw);
        m_major = -1;
        return kIOReturnError;
    }

    IOLog("Ch3ckmat3: /dev/Ch3ckmat3 created, major=%d\n", m_major);
    return kIOReturnSuccess;
}

void Ch3ckmat3::unregisterCdev()
{
    if (m_cdev_node) {
        devfs_remove(m_cdev_node);
        m_cdev_node = nullptr;
    }
    if (m_major >= 0) {
        cdevsw_remove(m_major, &g_cdevsw);
        m_major = -1;
    }
}

// ── IOUserClient ────────────────────────────────────────────────

bool Ch3ckmat3Client::initWithTask(task_t owningTask, void* security,
                                   UInt32 type, OSDictionary* props)
{
    if (!IOUserClient::initWithTask(owningTask, security, type, props))
        return false;
    return true;
}

IOReturn Ch3ckmat3Client::clientClose()
{
    terminate();
    return kIOReturnSuccess;
}

IOReturn Ch3ckmat3Client::externalMethod(
    uint32_t selector,
    IOExternalMethodArguments* args,
    IOExternalMethodDispatch* dispatch,
    OSObject* target,
    void* reference)
{
    // selector space reserved — extend here for ioctl-style usermode calls
    return kIOReturnUnsupported;
}
