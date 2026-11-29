# exp1 · Native print (Session 02, Example 1)

Plain C++ that runs on your PC with PlatformIO's `native` platform. No board, no upload.

```
gcc --version                  # host compiler must be on PATH
pio run -e native -t exec      # build and run
```

Expected output:

```
Hello from the PC!
2 + 3 = 5
```
