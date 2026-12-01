#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* ===================== IEEE 802.15.4 ===================== */
#define IEEE802154_CONF_DEFAULT_CHANNEL 26
#define IEEE802154_CONF_PANID 0xABCD

/* ===================== REDE & TABELA DE ROTAS ===================== */
/* Aumenta a capacidade para suportar os 7 motes + folga sem estourar */
#define NBR_TABLE_CONF_MAX_NEIGHBORS 16
#define NETSTACK_MAX_ROUTE_ENTRIES 16

/* Estabiliza a troca de "pai" e evita tempestades de DAO */
#define RPL_CONF_PARENT_SWITCH_THRESHOLD 96
#define RPL_CONF_DAO_EXPIRATION_TIMEOUT 120

/* ===================== ECONOMIA DE MEMÓRIA (RAM) ===================== */
/* Se você não usa a página web do Border Router (acessa direto por tunslip6/ping/CoAP),
   desativar o webserver economiza muita RAM no CC2650 */
#ifndef BORDER_ROUTER_CONF_WEBSERVER
#define BORDER_ROUTER_CONF_WEBSERVER 0
#endif

#if BORDER_ROUTER_CONF_WEBSERVER
#define UIP_CONF_TCP 1
#else
#define UIP_CONF_TCP 0
#endif

/* TX POWER — mesmo valor dos servidores */
#define CC26XX_RF_CONF_TX_POWER -21
#endif /* PROJECT_CONF_H_ */