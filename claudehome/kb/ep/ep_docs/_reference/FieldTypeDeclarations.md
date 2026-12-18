---
name: FieldTypeDeclarations
kind: reference
category: Guide
source: ep_guide/EP/FieldTypeDeclarations.htm
---

# FieldTypeDeclarations

Table of contents

Field type declarations

Supported field types

Field name requirements

Examples of field type declarations

## Field type declarations

Fields can be declared in the following ways:

- <type name> <field name> = <value>
- <field name> <type name> = <value>
- <field name> = <value>

If a name of the type is not specified, then the field type is deduced from the specified value. Field names may match the name of supported types. In case of <type name> <type name> = <value>, if one of <type name>s is STRING[N], then it is the type. Otherwise, the first <type name> is supposed to be the type of a field, and the rest is a field name (see also field name requirements).

## Supported field types

OneTick supports the following tick types.

- **byte** - 8-bit signed integer
- **short** - 16-bit signed integer
- **int** - 32-bit signed integer
- **uint** - 32-bit unsigned integer
- **long** - 64-bit signed integer
- **ulong** - 64-bit unsigned integer
- **float** - 32-bit floating point number
- **double** - 64-bit floating point number
- **decimal** - 128 bit base 10 floating point number
- **time32** - number of seconds since 01/01/1970 GMT
- timeoffset - number of milliseconds since the start of the current GMT day.
- **msectime** - number of milliseconds since 01/01/1970 GMT, the largest supported value corresponds to 12/31/9999 24:00:00 GMT
- **nsectime** - number of nanoseconds since 01/01/1970 GMT, the largest supported value corresponds to 12/31/2199 24:00:00 GMT
- **string[N]** - byte array (the default value for [N] is 64)
- **varstring** - variable length byte array
- **matrix** - variable length byte array

## Field name requirements

Field names can contain upper and lower case Latin letters, digits, spaces, and characters from the following string (without the quotes):

"`~!@#%%^&*|_.:?-+\/<>"

Also, a field name cannot be a number, cannot contain sequential colons, and cannot be the name of a reserved pseudo-field, such as _SYMBOL_NAME.

## Examples of field type declarations

```
long val1 = -897564111 (type is long, field name is 'val1')ulong val2 = 555777333 (type is ulong, name is 'val2')int val3 = 12 (type is int, name is 'val3')STRING[16] val4 = "string_value" (type is 16-byte string, field name is val4)STRING val5 = "string_value" (type is string of default (64-byte) size, field name is val5)
```
