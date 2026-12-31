<!-- cakeunbake:generated, do not edit by hand -->

[Prev](soundtool.md) | [Up](../../Home.md) | [Next](../text/fonts.md)

# streamrpc

Source: `src/sound/streamrpc.c`

## Data

### struct sceSifClientData

```c
struct sceSifClientData
```

Client record of the music stream RPC binding.

Behavior:

- streamRpcInit binds it and streamRpc calls the server through it.

## Functions

### streamRpcInit

```c
int streamRpcInit(void);
```

Pointer hazard: Loops forever while the bind succeeds but the server never appears.

Binds to the music stream RPC server on the IOP.

Behavior:

- Calls sceSifBindRpc for server 0x534a4521 repeatedly until the server pointer is set.

Returns: 0 once bound, -1 when a bind call fails

### streamRpc

```c
int streamRpc(int command, int *data);
```

Sends one command to the music stream server and returns its reply.

Behavior:

- Makes a blocking RPC. Commands 0x8020 to 0x802f send 64 bytes read from `data`; all others send the value of `data` itself in a 16 byte packet. The reply overwrites the shared send buffer.

Parameters:

- `command`: stream command code
- `data`: for 0x802x, a buffer of at least 64 readable bytes holding a file name; otherwise an integer value passed as a pointer

Returns: the first word of the server reply

Note: The client MUST be bound by streamRpcInit first.

---

## Related

- Uses: [sifrpc](../../include/sifrpc.md)
- Used By: none
- Related Blobs: none
