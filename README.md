# Coyotefuzz
Coyotefuzz is a general-purpose fuzzer written in C that is used for finding bugs by testing edge cases.

## Installation
Coyotefuzz doesn't require any dependencies, so you can install Coyotefuzz by running these commands in every distro:
```bash
git clone https://github.com/parssarica/coyotefuzz.git
cd coyotefuzz
make && sudo make install
```

## Basic usage
After installation, you can just start Coyotefuzz by writing "Coyotefuzz" into the terminal:
```
coyotefuzz@coyotefuzz:~$ coyotefuzz
```

After starting, you can type in a string (any kind of string) to the user input prompt and press enter.
```
coyotefuzz@coyotefuzz:~$ coyotefuzz
aRandomString
aRadJomSt
n
```

Coyotefuzz uses the Unix time as a seed, so you will get a different output every time unless you specify a seed:
```
coyotefuzz@coyotefuzz:~$ coyotefuzz
aRandomString
aRandomStrhng
coyotefuzz@coyotefuzz:~$ coyotefuzz
aRandomString
aaaRandomString
coyotefuzz@coyotefuzz:~$ coyotefuzz --seed 10 # But if you specify a seed...
aRandomString
aRandomStrinG
coyotefuzz@coyotefuzz:~$ coyotefuzz --seed 10
aRandomString
aRandomStrinG
```

If you don't want to type the same string again and again, you can use "-s" option to specify the string in the arguments. If the string the program will work on includes some non-printable characters, you should use "-f" option, which makes the program read the string from a file. Finally, there's the "--strip" option, which removes the newline character at the end of the string. This character will be in the string unless you specify this option or read from a file that doesn't include it.

## Other options
### Mutations
Coyotefuzz uses mutations that change the string in various ways. There are 40 mutations in Coyotefuzz. They are all enabled in Coyotefuzz, except for two, the first one duplicates a random byte, and the second one duplicates a substring thousands of times, which makes the other mutations slower (because they will need to work on a larger string) and if the substring is a few MBs, then the output will be GBs. Anyway, if you want to toggle these mutations, you can use "-m" parameter. Here is an example usage:
```
coyotefuzz@coyotefuzz:~$ coyotefuzz -s "String" -m 1,3,5,13,33,37 --seed 10
```
Mutations 1,3,5,13,33,37 are bitflip, binarize, byte overwrite, increment, xor and not. You can get a list of mutations which includes their IDs and their explanations by adding argument "--help-mutations". Also Coyotefuzz doesn't run every mutation on the string. It chooses a random mutation and applies it to the string. Unless a recursive mutation is used. If a recursive mutation is used, Coyotefuzz mutates the mutated string again. If you want to disable it, you can use the "--disable-recursive-mutations" option. Finally, there is an option called "--allow-big-mutations". That option enables thousandize byte and thousandize substring mutations. This option is only used if no mutations were specified with the -m parameter.

### Output
Coyotefuzz's default output is stdout, but you can change it. For example, if you want to write the outputs to a file, you can use the "-o" option and specify the file.
```
coyotefuzz@coyotefuzz:~$ coyotefuzz -s "String" --seed 10 -o output.txt
coyotefuzz@coyotefuzz:~$ ls
output.txt
coyotefuzz@coyotefuzz:~$
```
Also, you can send the outputs to a server over TCP by specifying IP and port in this format: 1.2.3.4:5678. Here is an example:
```
# Client
coyotefuzz@coyotefuzz:~$ coyotefuzz -s "String" --seed 10 -o 127.0.0.1:1234
# Server
coyotefuzz@coyotefuzz:~$ nc -l 1234
StrinG
coyotefuzz@coyotefuzz:~$
```
If you want to specify the type manually, you can use "-t" parameter. By the default, it's in "auto", which automatically chooses the type from the output parameter. There won't be any need to use this parameter usually, except when you want the output file's name to be "127.0.0.1:8080". Here's an example for this case:
```
coyotefuzz@coyotefuzz:~$ coyotefuzz -s "String" --seed 10 -o 127.0.0.1:8080 -t 2
coyotefuzz@coyotefuzz:~$ ls
127.0.0.1:8080
coyotefuzz@coyotefuzz:~$ cat 127.0.0.1:8080
StrinG
```
You can get a list of these types by using "--help-types" parameter.

### Multiple outputs

If you use the "-n" parameter, you can get multiple outputs. Like this:
```
coyotefuzz@coyotefuzz:~$ coyotefuzz -s "String" --seed 10 -n 2
StrinG
StriNg
```

This isn't the same as recursive mutations. Recursive mutations mutate the mutated string, while the original string is mutated with different mutations here.

### Delay

You can make Coyotefuzz delay a little bit after showing each output. Here is an example:
```
coyotefuzz@coyotefuzz:~$ coyotefuzz -s "String" --seed 10 -n 10 -d 500
```

This command shows the outputs with 500 milliseconds (half a second) of delay.

### Showing last output

You can make Coyotefuzz only show the last output. Here is an example:
```
coyotefuzz@coyotefuzz:~$ coyotefuzz -s "String" --last -n 10
```

You might need this when feeding your program with pipe and see crash. To exactly find the input causing the crash, change the number of inputs and use the `--last` option.

### Setting seperator

You can make Coyotefuzz print a seperator between outputs using `--seperator` flag. Here is an example:
```
coyotefuzz@coyotefuzz:~$ coyotefuzz -s "String" --seperator "--SEPERATOR--" -n 10
String
--SEPERATOR--Srrinf	--SEPERATOR--String
--SEPERATOR--ring--SEPERATOR--String
--SEPERATOR--String
--SEPERATOR--String
--SEPERATOR--Stringngngngngng
--SEPERATOR--String--SEPERATOR--rtSing
--SEPERATOR--
```
