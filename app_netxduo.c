/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_netxduo.c
  * @author  MCD Application Team
  * @brief   NetXDuo applicative file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* USER CODE END Header */

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/* Includes ------------------------------------------------------------------*/
#include "app_netxduo.h"

/* Private includes ----------------------------------------------------------*/
#include "nxd_dhcp_client.h"
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include "main.h"











/* =========================================================
   SETTINGS
   ========================================================= */
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TX_THREAD      NxAppThread;
NX_PACKET_POOL NxAppPool;
NX_IP          NetXDuoEthIpInstance;
//TX_SEMAPHORE   DHCPSemaphore;
//NX_DHCP        DHCPClient;
/* USER CODE BEGIN PV */




uint16_t adc_buffer[ADC_SAMPLES];
NX_TCP_SOCKET TCPSocket;
NX_PACKET *packet_ptr;

NXD_ADDRESS server_ip;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
static VOID nx_app_thread_entry (ULONG thread_input);
static VOID ip_address_change_notify_callback(NX_IP *ip_instance, VOID *ptr);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/**
  * @brief  Application NetXDuo Initialization.
  * @param memory_ptr: memory pointer
  * @retval int
  */
UINT MX_NetXDuo_Init(VOID *memory_ptr)
{
  UINT ret = NX_SUCCESS;
  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;
  CHAR *pointer;

  /* USER CODE BEGIN MX_NetXDuo_MEM_POOL */
  /* USER CODE END MX_NetXDuo_MEM_POOL */

  /* USER CODE BEGIN 0 */

  /* USER CODE END 0 */

  /* Initialize the NetXDuo system. */
  nx_system_initialize();

    /* Allocate the memory for packet_pool.  */
  if (tx_byte_allocate(byte_pool, (VOID **) &pointer, NX_APP_PACKET_POOL_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

  /* Create the Packet pool to be used for packet allocation,
   * If extra NX_PACKET are to be used the NX_APP_PACKET_POOL_SIZE should be increased
   */
  ret = nx_packet_pool_create(&NxAppPool, "NetXDuo App Pool", DEFAULT_PAYLOAD_SIZE, pointer, NX_APP_PACKET_POOL_SIZE);

  if (ret != NX_SUCCESS)
  {
    return NX_POOL_ERROR;
  }

    /* Allocate the memory for Ip_Instance */
  if (tx_byte_allocate(byte_pool, (VOID **) &pointer, Nx_IP_INSTANCE_THREAD_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

   /* Create the main NX_IP instance */
  ret = nx_ip_create(&NetXDuoEthIpInstance, "NetX Ip instance", IP_ADDRESS(192,168,56,200),IP_ADDRESS(255,255,255,0) , &NxAppPool, nx_stm32_eth_driver,
                     pointer, Nx_IP_INSTANCE_THREAD_SIZE, NX_APP_INSTANCE_PRIORITY);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_SUCCESSFUL;
  }

    /* Allocate the memory for ARP */
  if (tx_byte_allocate(byte_pool, (VOID **) &pointer, DEFAULT_ARP_CACHE_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

  /* Enable the ARP protocol and provide the ARP cache size for the IP instance */

  /* USER CODE BEGIN ARP_Protocol_Initialization */

  /* USER CODE END ARP_Protocol_Initialization */

  ret = nx_arp_enable(&NetXDuoEthIpInstance, (VOID *)pointer, DEFAULT_ARP_CACHE_SIZE);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_SUCCESSFUL;
  }

  /* Enable the ICMP */

  /* USER CODE BEGIN ICMP_Protocol_Initialization */

  /* USER CODE END ICMP_Protocol_Initialization */

  ret = nx_icmp_enable(&NetXDuoEthIpInstance);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_SUCCESSFUL;
  }

  /* Enable TCP Protocol */

  /* USER CODE BEGIN TCP_Protocol_Initialization */

  /* USER CODE END TCP_Protocol_Initialization */

  ret = nx_tcp_enable(&NetXDuoEthIpInstance);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_SUCCESSFUL;
  }

  /* Enable the UDP protocol required for  DHCP communication */

  /* USER CODE BEGIN UDP_Protocol_Initialization */

  /* USER CODE END UDP_Protocol_Initialization */

  ret = nx_udp_enable(&NetXDuoEthIpInstance);

  if (ret != NX_SUCCESS)
  {
    return NX_NOT_SUCCESSFUL;
  }

   /* Allocate the memory for main thread   */
  if (tx_byte_allocate(byte_pool, (VOID **) &pointer, NX_APP_THREAD_STACK_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

  /* Create the main thread */
  ret = tx_thread_create(&NxAppThread, "NetXDuo App thread", nx_app_thread_entry , 0, pointer, NX_APP_THREAD_STACK_SIZE,
                         NX_APP_THREAD_PRIORITY, NX_APP_THREAD_PRIORITY, TX_NO_TIME_SLICE, TX_AUTO_START);

  if (ret != TX_SUCCESS)
  {
    return TX_THREAD_ERROR;
  }

  /* Create the DHCP client */

  /* USER CODE BEGIN DHCP_Protocol_Initialization */

  /* USER CODE END DHCP_Protocol_Initialization */

  //ret = nx_dhcp_create(&DHCPClient, &NetXDuoEthIpInstance, "DHCP Client");

  //if (ret != NX_SUCCESS)
  {
    //return NX_DHCP_ERROR;
  }

  /* set DHCP notification callback  */
  //tx_semaphore_create(&DHCPSemaphore, "DHCP Semaphore", 0);

  /* USER CODE BEGIN MX_NetXDuo_Init */

  /* USER CODE END MX_NetXDuo_Init */

  return ret;
}

/**
* @brief  ip address change callback.
* @param ip_instance: NX_IP instance
* @param ptr: user data
* @retval none
*/
static VOID ip_address_change_notify_callback(NX_IP *ip_instance, VOID *ptr)
{
  /* USER CODE BEGIN ip_address_change_notify_callback */

  /* USER CODE END ip_address_change_notify_callback */
}

/**
* @brief  Main thread entry.
* @param thread_input: ULONG user argument used by the thread entry
* @retval none
*/
static VOID nx_app_thread_entry (ULONG thread_input)
{
  /* USER CODE BEGIN Nx_App_Thread_Entry 0 */

  /* USER CODE END Nx_App_Thread_Entry 0 */

  UINT ret = NX_SUCCESS;

  /* USER CODE BEGIN Nx_App_Thread_Entry 1 */

  /* USER CODE END Nx_App_Thread_Entry 1 */

  /* register the IP address change callback */
  ret = nx_ip_address_change_notify(&NetXDuoEthIpInstance, ip_address_change_notify_callback, NULL);
  if (ret != NX_SUCCESS)
  {
    /* USER CODE BEGIN IP address change callback error */

    /* USER CODE END IP address change callback error */
  }

  /* start the DHCP client */
  //ret = nx_dhcp_start(&DHCPClient);
  //if (ret != NX_SUCCESS)
  {
    /* USER CODE BEGIN DHCP client start error */

    /* USER CODE END DHCP client start error */
  }
  //printf("Looking for DHCP server ..\n");
  /* wait until an IP address is ready */
  //if(tx_semaphore_get(&DHCPSemaphore, TX_WAIT_FOREVER) != TX_SUCCESS)
  {
    /* USER CODE BEGIN DHCPSemaphore get error */

    /* USER CODE END DHCPSemaphore get error */
  }

  /* USER CODE BEGIN Nx_App_Thread_Entry 2 */
  UINT status;

          ULONG actual_status;

          ULONG server_ip = IP_ADDRESS(192,168,56,101);

          /* =====================================================
             START ADC + TIMER
             ===================================================== */

          /* =====================================================
             WAIT FOR ETHERNET LINK
             ===================================================== */
          

          

        
          nx_ip_status_check(&NetXDuoEthIpInstance,
                             NX_IP_LINK_ENABLED,
                             &actual_status,
                             TX_WAIT_FOREVER);

          /* =====================================================
             MAIN LOOP
             ===================================================== */

          while(1)
          {
              /* =================================================
                 CREATE TCP SOCKET
                 ================================================= */

              status = nx_tcp_socket_create(&NetXDuoEthIpInstance,
                                            &TCPSocket,
                                            "TCP Socket",
                                            NX_IP_NORMAL,
                                            NX_FRAGMENT_OKAY,
                                            NX_IP_TIME_TO_LIVE,
                                            1024,
                                            NX_NULL,
                                            NX_NULL);


              if(status != NX_SUCCESS)
              {
                  /* RED LED BLINK */

                  HAL_GPIO_TogglePin(GPIOB,
                                     GPIO_PIN_14);

                  tx_thread_sleep(100);

                  break;
              }

              /* =================================================
                 BIND SOCKET
                 ================================================= */

              status = nx_tcp_client_socket_bind(&TCPSocket,
                                                 NX_ANY_PORT,
                                                 NX_IP_PERIODIC_RATE);

              if(status != NX_SUCCESS)
              {
                  nx_tcp_socket_delete(&TCPSocket);

                  /* RED LED BLINK */

                  HAL_GPIO_TogglePin(GPIOB,
                                     GPIO_PIN_14);

                  tx_thread_sleep(100);

                  break;
              }

              /* =================================================
                 CONNECT TO LABVIEW SERVER
                 ================================================= */

              status = nx_tcp_client_socket_connect(&TCPSocket,
                                                    server_ip,
                                                    5000,
                                                    NX_IP_PERIODIC_RATE);

              if(status == NX_SUCCESS)
              {
                  /* =============================================
                     TCP CONNECTED
                     ============================================= */

                  /* GREEN LED ON */

                  HAL_GPIO_WritePin(GPIOB,
                                    GPIO_PIN_0,
                                    GPIO_PIN_SET);

                  /* RED LED OFF */

                  HAL_GPIO_WritePin(GPIOB,
                                    GPIO_PIN_14,
                                    GPIO_PIN_RESET);
              }
              else
              {
                  /* =============================================
                     RECONNECTING
                     ============================================= */

                  /* GREEN LED OFF */

                  HAL_GPIO_WritePin(GPIOB,
                                    GPIO_PIN_0,
                                    GPIO_PIN_RESET);

                  /* RED LED BLINK */

                  HAL_GPIO_TogglePin(GPIOB,
                                     GPIO_PIN_14);

                  nx_tcp_client_socket_unbind(&TCPSocket);

                  nx_tcp_socket_delete(&TCPSocket);

                  tx_thread_sleep(1);

                  continue;
              }

              /* =================================================
                 CONNECTED LOOP
                 ================================================= */


              while(1)
              {
                
                  char txbuf[64];
                  char txbuf[] = "Hello from STM32\r\n";

                  

                  


                  status = nx_packet_allocate(&NxAppPool,
                                              &packet_ptr,
                                              NX_TCP_PACKET,
                                              NX_IP_PERIODIC_RATE);

                  if(status != NX_SUCCESS)
                      break;

                  status = nx_packet_data_append(packet_ptr,
                                                 txbuf,
                                                 strlen(txbuf),
                                                 &NxAppPool,
                                                 NX_IP_PERIODIC_RATE);

                  if(status != NX_SUCCESS)
                  {
                      nx_packet_release(packet_ptr);
                      break;
                  }

                  status = nx_tcp_socket_send(&TCPSocket,
                                              packet_ptr,
                                              NX_IP_PERIODIC_RATE);

                  if(status != NX_SUCCESS)
                  {
                      nx_packet_release(packet_ptr);
                      break;
                  }

                  printf("ADC=%ld\r\n",(long)adc_value);

                  tx_thread_sleep(1);
              }


              /* =================================================
                 CONNECTION LOST
                 ================================================= */

              /* GREEN LED OFF */

              HAL_GPIO_WritePin(GPIOB,
                                GPIO_PIN_0,
                                GPIO_PIN_RESET);

              /* RED LED BLINK */

              HAL_GPIO_TogglePin(GPIOB,
                                 GPIO_PIN_14);

              /* =================================================
                 CLEANUP SOCKET
                 ================================================= */

              nx_tcp_socket_disconnect(&TCPSocket,
                                       NX_IP_PERIODIC_RATE);
              nx_tcp_client_socket_unbind(&TCPSocket);

              nx_tcp_socket_delete(&TCPSocket);

              tx_thread_sleep(100);
          }
}









  /* USER CODE END Nx_App_Thread_Entry 2 */


/* USER CODE BEGIN 2 */



/* USER CODE END 2 */