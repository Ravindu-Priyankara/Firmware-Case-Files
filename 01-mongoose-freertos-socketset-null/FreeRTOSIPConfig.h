#ifndef FREERTOS_IP_CONFIG_H
#define FREERTOS_IP_CONFIG_H

#define ipconfigUSE_IPv4                        1
#define ipconfigUSE_IPv6                        1
#define ipconfigUSE_TCP                         1
#define ipconfigUSE_UDP                         1
#define ipconfigSUPPORT_SELECT_FUNCTION         1
#define ipconfigUSE_DHCP                        0
#define ipconfigBYTE_ORDER                      pdFREERTOS_LITTLE_ENDIAN
#define ipconfigNUM_NETWORK_BUFFER_DESCRIPTORS  16
#define ipconfigEVENT_QUEUE_LENGTH              ( ipconfigNUM_NETWORK_BUFFER_DESCRIPTORS + 8 )
#define ipconfigNETWORK_MTU                     1500
#define ipconfigIP_TASK_STACK_SIZE_WORDS        512
#define ipconfigIP_TASK_PRIORITY                ( configMAX_PRIORITIES - 2 )

#endif /* FREERTOS_IP_CONFIG_H */

