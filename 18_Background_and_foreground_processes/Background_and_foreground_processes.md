# notes

## stopping (Background) 
```sh
ctrl + z
```
or
```sh
./a.out &
```

it sends SIGTSTOP

## bringing back to foreground
```sh
fg <id>
```
it sends SIGCONT