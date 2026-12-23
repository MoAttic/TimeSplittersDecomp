<!-- cakeunbake:generated, do not edit by hand -->

[Prev](soundtool.md) | [Up](../../Home.md) | [Next](../text/text.md)

# streamrpc

Source: `src/sound/streamrpc.c`

## Data

### struct sceSifClientData

```c
struct sceSifClientData
```

No docblock yet.

## Functions

### stream_RPCinit

```c
int stream_RPCinit(void);
```

Binds to the stream RPC server on the IOP.

Returns: 0 on success, -1 when the bind fails.

### stream_RPC

```c
int stream_RPC(int command, int *data);
```

Sends one command to the stream server and returns its answer.

Parameters:

- `command`: Command code.
- `data`: Argument value, or a file name pointer for the open command.

Returns: First word of the server reply.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
