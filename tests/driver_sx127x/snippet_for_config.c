// Remplacez par votre identifiant
static const char MY_ID[] = "67";
const uint8_t LORACHAT_BW = LORA_BW_125_KHZ;
const uint8_t LORACHAT_SF = 12;
const uint8_t LORACHAT_CR = 5;
const uint32_t LORACHAT_CH = 868100000;
const char LORACHAT_SW[] = "34";
const bool LORACHAT_IMPLICIT = 0;
const bool LORACHAT_CRC = 1;

uint16_t bw_const_to_mhz(uint8_t c) {
    switch(c) {
        case 0:
            return 125;
        case 1:
            return 250;
        case 2:
            return 500;
        default:
            return 0;
    }
}

int lorachat_setup_cmd(int argc, char **argv)
{

    // Use argc and argv like in init
    (void)argc;
    (void)argv;

    /* Configure radio device */
    netdev_t *netdev = &sx127x.netdev;

    uint8_t lora_cr = (uint8_t)(LORACHAT_CR - 4);
    // uint8_t lora_sf = LORACHAT_SF;

    netdev->driver->set(netdev, NETOPT_BANDWIDTH,
                        &LORACHAT_BW, sizeof(LORACHAT_BW));
    netdev->driver->set(netdev, NETOPT_SPREADING_FACTOR,
                        &LORACHAT_SF, sizeof(LORACHAT_SF));
    netdev->driver->set(netdev, NETOPT_CODING_RATE,
                        &lora_cr, sizeof(lora_cr));
    netdev->driver->set(netdev, NETOPT_CHANNEL_FREQUENCY, &LORACHAT_CH,
                        sizeof(LORACHAT_CH));
    uint8_t syncword = fmt_hex_byte(LORACHAT_SW);
    netdev->driver->set(netdev, NETOPT_SYNCWORD, &syncword,
                        sizeof(syncword));
    _set_opt(netdev, NETOPT_INTEGRITY_CHECK, LORACHAT_CRC, "CRC check");
    _set_opt(netdev, NETOPT_FIXED_HEADER, LORACHAT_IMPLICIT, "implicit header");

    printf("[Info] setup: configuration set with success.\n"
           "Parameters: {"
           "channel: %lu, "
           "bandwidth: %u MHz, "
           "spreading factor: %u, "
           "coding rate: %u, "
           "sync word: %s, "
           "CRC: %d, "
           "Implicit: %d"
           "}",
           LORACHAT_CH, bw_const_to_mhz(LORACHAT_BW), LORACHAT_SF, LORACHAT_CR, LORACHAT_SW,
           LORACHAT_CRC, LORACHAT_IMPLICIT);

    return 0;
}

// To add to static const shell_command_t shell_commands[] = 
{"setup_lorachat", "Setup the device for LoRaChat communication", lorachat_setup_cmd},

