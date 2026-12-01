#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

/* Canal IEEE 802.15.4 — canal 26 tem menor sobreposição com Wi-Fi */
#define IEEE802154_CONF_DEFAULT_CHANNEL 26

/* Logs */
#define LOG_CONF_LEVEL_APP LOG_LEVEL_INFO

/* ===================== TX POWER ===================== */
//  -21 dBm */
#define CC26XX_RF_CONF_TX_POWER -21

#endif /* PROJECT_CONF_H_ */
