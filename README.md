# WebServ

A non-blocking, single-threaded HTTP server written in C++98. It serves static files, accepts uploads and runs CGI scripts, using a configuration file inspired by Nginx.

Built as a team project for the 42 curriculum at 1337 Khouribga.

![WebServ serving a page in the browser](docs/screenshot.png)

## Features

- `GET`, `POST` and `DELETE` requests
- Many client connections handled in one thread with `poll()`
- CGI scripts selected by file extension
- File uploads, directory listing, redirects and custom error pages
- Virtual hosts and per-route settings
- Cookies and sessions with expiration

Every directive is described in the [configuration guide](docs/CONFIGURATION.md).

## Tech stack

C++98, POSIX sockets, `poll()`, `fork()`/`execve()`, Make

## Install and run

You need Linux, a C++ compiler and Make. The CGI example also needs Python 3 at `/usr/bin/python3`.

```bash
git clone https://github.com/osouadi/WebServ.git
cd WebServ
make
sed "s|/path/to/WebServ|$PWD|" configs/configFile.conf > local.conf
./webserv local.conf
```

The `sed` command fills in your folder, because `root` needs an absolute path. Then open <http://127.0.0.1:5500>.

Try an upload and a delete from another terminal:

```bash
curl --data-binary "hello" -H "Content-Type: text/plain" http://127.0.0.1:5500/files/note.txt
curl http://127.0.0.1:5500/files/note.txt
curl -X DELETE http://127.0.0.1:5500/files/note.txt
```

Temporary files go to `/tmp/`. Change `TMP` in the Makefile to use another folder.

## Team

- [osouadi](https://github.com/osouadi) (me): URL parsing, HTTP responses, `GET`/`POST`/`DELETE` handling, static files, uploads, directory listing, sessions, error pages and CGI, from the request passed to the script to parsing its output
- ebabkran: event loop and connection handling
- ybahmaz: HTTP request parsing and configuration file

## What I learned

- How to turn a parsed HTTP request into a correct response
- How to send files and script output in parts so a slow client doesn't block the others
- How to run a CGI script in a child process and handle its output and failures

## Resources

- *The Linux Programming Interface*, Michael Kerrisk
- [RFC 1945: HTTP/1.0](https://datatracker.ietf.org/doc/html/rfc1945), [RFC 2616: HTTP/1.1](https://datatracker.ietf.org/doc/html/rfc2616) and [RFC 3875: CGI 1.1](https://datatracker.ietf.org/doc/html/rfc3875)
