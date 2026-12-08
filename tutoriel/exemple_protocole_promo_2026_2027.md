# Tigrou Communication Protocol (TCP)

##  Glossary

`Data` and `Command` defines different message types with various functions. 

## Packet format

```
0 ----------------- 1 ----------------- 2 ----------------- 3
0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2
+---------------+---------------+---------------+---------------+
| ID_Source...  | Receive mode  | ID_Dest...    | ':'           |
+---------------+---------------+---------------+---------------+
| Num message...| Payload...                                    |
+---------------+-----------------------------------------------+
```

| Champ              | Signification                                                                                                                                | Taille       |
| ------------------ | -------------------------------------------------------------------------------------------------------------------------------------------- | ------------ |
| ID\_(Source\|Dest) | ID from message sender (resp. destination)                                                                                                   | Min. 1 byte  |
| Receive mode       | Should destination be interpreted as a channel. Possible values are '@' to indicate a single recipient address or '#' to indicate a channel. | 1 byte       |
| ':'                | Separator between fields                                                                                                                     | 1 byte       |
| Num message        | Ascii representation of sender's message counter                                                                                             | Min. 1 byte  |
| Payload            | Actual message data                                                                                                                          | Min 0 bytes. |
|                    |                                                                                                                                              |              |

A single message CAN take up to 127 bytes. The minimum size is 6 bytes. A field with value in quotes indicates a litteral (i.e. ':' means: "The litteral ':'). An ID CAN be made of multiple characters and represents either an user or a channel. '*' as recipient MUST be interpreted as a broadcast message.


## Payload format

A payload can be either `Data` or `Command`. Every message that does not match the `Command` pattern SHOULD be interpreted as `Data`. 

### Command pattern

A `Command` message follows the pattern:  

`/<Keyword>:<Parameters>`


Multiple `Parameters` (if applicable) are separated by spaces (` `, ASCI 32). `Keyword` describes the action triggered by the command message. Parameters required are defined in the following table, a comma indicates a different parameter. 


| `Keyword` | `Parameters`                           | Action                                                                                                                |
| --------- | -------------------------------------- | --------------------------------------------------------------------------------------------------------------------- |
| `rdv`     | Channel (in Hertz), `SF<(7..12)>BW<n>` | Proposes to the recipient to meet on the specified channel with a `n` bandwidth using the given spreading factor `SF` |
| `sos`     | GNSS Position                          | Sends an emergency message with the user's geographical position. Precision is up to user's device.                   |
| `lpp`     | Telemetry                              | Sends a string representing the telemetry of the node   in the Cayenne LPP format.                                    |
| `iam`     | A status message to send               | Sends a status message                                                                                                |
| `ping`    | N/A                                    | Requests a response containing link diagnostic data                                                                   |
| `pong`    | Request message number, SNR, RSSI      | Answers a ping request. Contains the `ping` message number, the SNR and RSSI of the link.                             |
|           |                                        |                                                                                                                       |

### Data message

This message is a raw string of ASCII characters. Interpretation is left to user device. A data message starts with a semi-colon caracter `:`. 
