---
name: WRITE_TO_SMTP
kind: event_processor
category: Output Adapter
source: ep_guide/EP/OMD/WRITE_TO_SMTP.htm
---

# WRITE_TO_SMTP

**Type:** Output Adapter

**Description:** Writes the input tick series into SMTP.

It requires access control, by default.

In addition, you need to add the following entries to the main configuration file:

```
LOAD_SMTP_UDEP = trueSMTP.SERVERSMTP.ENCRYPTION_TYPE OPENSSL/NONE (default OPENSSL)SMTP.PORT default 465 if ENCRYPTION_TYPE is OPENSSL else 25SMTP.ACCOUNTSMTP.PASSWORD
```

Python class name: Omd_writeToSmtp

**Parameters:**

- **MSG_BODY_FIELD_NAME** (string)

The field name which value should go as a message body.
 It is not necessary to fill this if the input tick fields count is one. The input field type should be either string or varstring.

- **Sender** (string)

Changes the value of the MAIL FROM header and the sender's address in the body of the email.
 If it matches the name of the field and the field is either string or varstring, then the field's value is used.

- **To** (string)

Receivers, represented as a comma-separated list.
 If any element in the list matches the name of the field and the field is either string or varstring, then the field's value is used.

- **Cc** (string)

CC Receivers, represented as a comma-separated list.
 If any element in the list matches the name of the field and the field is either string or varstring, then the field's value is used.

- **Bcc** (string)

BCC Receivers, represented as a comma-separated list.
 If any element in the list matches the name of field and the field is either string or varstring, then the field's value is used.

- **Subject** (string)

Subject of the message.
 If it matches the name of the field and the field is either string or varstring, then the field's value is used.

- **PROPAGATE_TICKS** (Boolean)

Switches on the propagation of ticks. If set to true, ticks are propagated.
 Default: true

- **TREAT_CONNECTION_ERRORS_AS_WARNINGS** (Boolean)

Treat connection errors as warnings. If set to true, connection errors are treated as warnings.
 Default: false

- **LOGGING_LEVEL** (int)

Specifies the logging level. Possible values are 0(lowest), 1, 2, 3(highest).
 Default: 2

**Examples:**

The usage example of the EP shown below:

```
OMD::WRITE_TO_SMTP(MSG_BODY_FIELD_NAME=some_fild,To="to_fild,to@somemail.com,to2@somemail.com",Cc="cc@somemail.com",Bcc="bcc@somemail.com",Subject="some_subject")
```

The example of configuration file is shown below:

```
LOAD_SMTP_UDEP=TRUESMTP.SERVER="smtp.gmail.com"SMTP.PORT="465"SMTP.ENCRYPTION_TYPE="OPENSSL"SMTP.ACCOUNT="SomeMail@gmail.com"SMTP.PASSWORD="SomePassword"
```

The example of access control file is shown below:

```
<event_processors> <ep id="OMD::WRITE_TO_SMTP" EXECUTE_ACCESS="true" /></event_processors>
```

[Output Adapters](../_reference/OutputAdapters.md)

[Catalog of built-in event processors](../_reference/EventProcessors.md)

Alphabetical list of built-in event processors

[Catalog of Built-in Functions](../_reference/BuiltIn.md)

Tags: Write.Data, output, SMTP, external, write
