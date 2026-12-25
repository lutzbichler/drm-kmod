/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Lutz Bichler (Lutz.Bichler@gmail.com)
 */

#include <dev/intel/mei.h>

#include <sys/param.h>
#include <sys/kernel.h>
#include <sys/lock.h>
#include <sys/module.h>
#include <sys/sx.h>

#include <dev/intel/mei.h>

#include <linux/component.h>
#include <linux/device.h>
#include <linux/module.h>
#include <linux/slab.h>

#include <drm/intel/i915_component.h>
#include <drm/intel/i915_gsc_proxy_mei_interface.h>

#define MEI_GSC_PROXY_HOST_ADDR 2
#define MEI_GSC_PROXY_TIMEOUT   5

/* GSC proxy client UUID: 0f73db04-97ab-4125-b893-e904ad0d5464 */
static const uint8_t gsc_proxy_uuid[] = {
    0x04, 0xdb, 0x73, 0x0f, 0xab, 0x97, 0x25, 0x41,
    0xb8, 0x93, 0xe9, 0x04, 0xad, 0x0d, 0x54, 0x64
};

static struct sx gsc_proxy_lock;
SX_SYSINIT(gsc_proxy_lock, &gsc_proxy_lock, "lkpi_gsc_proxy");

static struct {
    struct device *dev;
    const struct component_ops *ops;
    struct device *mei_dev;
    struct mei_session *sess;
    bool bound;
} gsc_proxy_state;

static struct device *
gsc_proxy_alloc_lkpi_dev(device_t bsddev)
{
    struct device *dev;

    dev = kzalloc(sizeof(*dev), GFP_KERNEL);
    if (dev == NULL)
        return (NULL);

    dev->bsddev = bsddev;
    kobject_init(&dev->kobj, &linux_dev_ktype);
    spin_lock_init(&dev->devres_lock);
    INIT_LIST_HEAD(&dev->devres_head);
    dev_set_name(dev, "%s", device_get_nameunit(bsddev));

    return (dev);
}


static int
gsc_proxy_send(struct device *dev, const void *buf, size_t len)
{
    int error;

    sx_xlock(&gsc_proxy_lock);
    if (dev == NULL || gsc_proxy_state.mei_dev != dev) {
        sx_xunlock(&gsc_proxy_lock);
        return (-ENODEV);
    }

    if (gsc_proxy_state.sess == NULL) {
        error = mei_client_connect(dev->bsddev, gsc_proxy_uuid,
            &gsc_proxy_state.sess);
        if (error != 0) {
            sx_xunlock(&gsc_proxy_lock);
            device_printf(dev->bsddev, "GSC proxy connect failed %d\n", error);
            return (-error);
        }
    }

    error = mei_client_send(gsc_proxy_state.sess, buf, len,
        MEI_GSC_PROXY_TIMEOUT);
    if (error == ENOTCONN) {
        mei_client_disconnect(gsc_proxy_state.sess);
        gsc_proxy_state.sess = NULL;
        error = mei_client_connect(dev->bsddev, gsc_proxy_uuid,
            &gsc_proxy_state.sess);
        if (error == 0)
            error = mei_client_send(gsc_proxy_state.sess, buf, len,
                MEI_GSC_PROXY_TIMEOUT);
    }
    sx_unlock(&gsc_proxy_lock);

    if (error != 0)
        return (-error);

    return ((int)len);
}

static int
gsc_proxy_recv(struct device *dev, void *buf, size_t len)
{
    size_t got = 0;
    int error;

    sx_xlock(&gsc_proxy_lock);
    if (dev == NULL || gsc_proxy_state.mei_dev != dev) {
        sx_xunlock(&gsc_proxy_lock);
        return (-ENODEV);
    }

    if (gsc_proxy_state.sess == NULL) {
        sx_xunlock(&gsc_proxy_lock);
        return (-ENOTCONN);
    }

    error = mei_client_recv(gsc_proxy_state.sess, buf, len, &got,
        MEI_GSC_PROXY_TIMEOUT);
    sx_xunlock(&gsc_proxy_lock);

    if (error != 0)
        return (-error);

    return ((int)got);
}

static const struct i915_gsc_proxy_component_ops gsc_proxy_component_ops = {
    .owner = THIS_MODULE,
    .send = gsc_proxy_send,
    .recv = gsc_proxy_recv,
};

static struct i915_gsc_proxy_component gsc_proxy_component = {
    .ops = &gsc_proxy_component_ops,
};

static void
gsc_proxy_try_bind_locked(void)
{
    int error;

    sx_assert(&gsc_proxy_lock, SA_XLOCKED);
    if (gsc_proxy_state.bound)
        return;

    if (gsc_proxy_state.dev == NULL || gsc_proxy_state.ops == NULL ||
        gsc_proxy_state.mei_dev == NULL)
        return;

    gsc_proxy_component.mei_dev = gsc_proxy_state.mei_dev;

    error = gsc_proxy_state.ops->bind(gsc_proxy_state.dev,
        gsc_proxy_state.mei_dev, &gsc_proxy_component);
    if (error == 0)
        gsc_proxy_state.bound = true;
    else
        gsc_proxy_component.mei_dev = NULL;
}

static void
gsc_proxy_try_unbind_locked(void)
{
    sx_assert(&gsc_proxy_lock, SA_XLOCKED);

    if (gsc_proxy_state.bound) {
        gsc_proxy_state.ops->unbind(gsc_proxy_state.dev,
            gsc_proxy_state.mei_dev, &gsc_proxy_component);
        gsc_proxy_component.mei_dev = NULL;
        gsc_proxy_state.bound = false;
    }

    if (gsc_proxy_state.sess != NULL) {
        mei_client_disconnect(gsc_proxy_state.sess);
        gsc_proxy_state.sess = NULL;
    }
}

static void
gsc_proxy_on_component_add(struct device *dev, const struct component_ops *ops)
{
    sx_xlock(&gsc_proxy_lock);
    gsc_proxy_state.dev = dev;
    gsc_proxy_state.ops = ops;
    gsc_proxy_try_bind_locked();
    sx_xunlock(&gsc_proxy_lock);
}

static void
gsc_proxy_on_component_del(struct device *dev, const struct component_ops *ops)
{
    sx_xlock(&gsc_proxy_lock);
    if (gsc_proxy_state.dev == dev && gsc_proxy_state.ops == ops) {
        gsc_proxy_try_unbind_locked();
        gsc_proxy_state.dev = NULL;
        gsc_proxy_state.ops = NULL;
    }
    sx_xunlock(&gsc_proxy_lock);
}

static void
gsc_proxy_attach(device_t bsddev, void *arg __unused)
{
    struct device *dev;

    dev = gsc_proxy_alloc_lkpi_dev(bsddev);
    if (dev == NULL)
        return;

    sx_xlock(&gsc_proxy_lock);
    gsc_proxy_state.mei_dev = dev;
    gsc_proxy_try_bind_locked();
    sx_xunlock(&gsc_proxy_lock);
}

static void
gsc_proxy_detach(device_t bsddev, void *arg __unused)
{
    struct device *dev = NULL;

    sx_xlock(&gsc_proxy_lock);
    if (gsc_proxy_state.mei_dev != NULL &&
        gsc_proxy_state.mei_dev->bsddev == bsddev) {
        gsc_proxy_try_unbind_locked();
        dev = gsc_proxy_state.mei_dev;
        gsc_proxy_state.mei_dev = NULL;
    }
    sx_xunlock(&gsc_proxy_lock);

    if (dev != NULL)
        put_device(dev);
}

static struct lkpi_component_provider gsc_proxy_provider = {
    .type = I915_COMPONENT_GSC_PROXY,
    .on_component_add = gsc_proxy_on_component_add,
    .on_component_del = gsc_proxy_on_component_del,
};

static int
gsc_proxy_modevent(module_t mod, int type, void *data)
{
    int error;

    switch (type) {
    case MOD_LOAD:
        error = lkpi_register_component_provider(&gsc_proxy_provider);
        if (error != 0)
            return (-error);

        error = mei_register_notify(gsc_proxy_attach, gsc_proxy_detach, NULL);
        if (error != 0) {
            lkpi_unregister_component_provider(&gsc_proxy_provider);
            return (error);
        }
        return (0);

    case MOD_UNLOAD:
        mei_unregister_notify(gsc_proxy_attach, gsc_proxy_detach, NULL);

        sx_xlock(&gsc_proxy_lock);
        gsc_proxy_try_unbind_locked();
        gsc_proxy_state.dev = NULL;
        gsc_proxy_state.ops = NULL;
        gsc_proxy_state.mei_dev = NULL;
        sx_xunlock(&gsc_proxy_lock);

        lkpi_unregister_component_provider(&gsc_proxy_provider);
        return (0);

    default:
        return (EOPNOTSUPP);
    };
}

static moduledata_t gsc_proxy_mod = {
    "linuxkpi_gsc_proxy",
    gsc_proxy_modevent,
    NULL
};

/* -------------------------------------------------------------------------- */
DECLARE_MODULE(linuxkpi_gsc_proxy, gsc_proxy_mod, SI_SUB_DRIVERS, SI_ORDER_ANY);
MODULE_VERSION(linuxkpi_gsc_proxy, 1);
MODULE_DEPEND(linuxkpi_gsc_proxy, linuxkpi, 1, 1, 1);
MODULE_DEPEND(linuxkpi_gsc_proxy, mei, 1, 1, 1);