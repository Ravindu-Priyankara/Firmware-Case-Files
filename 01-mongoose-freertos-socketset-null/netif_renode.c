/* netif_renode.c */
#include "FreeRTOS.h"
#include "FreeRTOS_IP.h"
#include "NetworkInterface.h"
#include "NetworkBufferManagement.h"

static BaseType_t xRenodeInit(NetworkInterface_t *pxInterface) {
    (void)pxInterface;
    return pdPASS; /* Pretend link is up immediately */
}

static BaseType_t xRenodeOutput(NetworkInterface_t *pxInterface,
                                NetworkBufferDescriptor_t *const pxDescriptor,
                                BaseType_t xReleaseAfterSend) {
    (void)pxInterface;
    if (xReleaseAfterSend != pdFALSE) {
        vReleaseNetworkBufferAndDescriptor(pxDescriptor);
    }
    return pdTRUE;
}

static BaseType_t xRenodeGetPhyLinkStatus(NetworkInterface_t *pxInterface) {
    (void)pxInterface;
    return pdTRUE;
}

NetworkInterface_t *pxFillInterfaceDescriptor(BaseType_t xEMACIndex,
                                              NetworkInterface_t *pxInterface) {
    (void)xEMACIndex;
    pxInterface->pcName = "renode0";
    pxInterface->pvArgument = NULL;
    pxInterface->pfInitialise = xRenodeInit;
    pxInterface->pfOutput = xRenodeOutput;
    pxInterface->pfGetPhyLinkStatus = xRenodeGetPhyLinkStatus;
    FreeRTOS_AddNetworkInterface(pxInterface);
    return pxInterface;
}

