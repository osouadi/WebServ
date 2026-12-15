*This project has been created as part of the 42 curriculum by ebabkran, osouadi and ybahmaz*

```
██╗    ██╗███████╗██████╗ ███████╗███████╗██████╗ ██╗   ██╗
██║    ██║██╔════╝██╔══██╗██╔════╝██╔════╝██╔══██╗██║   ██║
██║ █╗ ██║█████╗  ██████╔╝███████╗█████╗  ██████╔╝██║   ██║
██║███╗██║██╔══╝  ██╔══██╗╚════██║██╔══╝  ██╔══██╗╚██╗ ██╔╝
╚███╔███╔╝███████╗██████╔╝███████║███████╗██║  ██║ ╚████╔╝ 
 ╚══╝╚══╝ ╚══════╝╚═════╝ ╚══════╝╚══════╝╚═╝  ╚═╝  ╚═══╝
```
---
# Table of Content:
1. [Description](#Description)
2. [Instructions](#Instructions)
   - [Build](#Build)
   - [Run](#Run)
   - [Config file](#Config-file)
3. [Resources](#Resources)
   - [Documentation](#Documentation)
   - [AI use](#AI-use)

4. [Decision chart](#Decision-chart)
5. [Features](#Features)
   - [Configuration](#Configuration)
   - [Methods](#Methods)
     - [GET](#GET)
     - [POST](#POST)
     - [DELETE](#DELETE)

   - [Connection management](#Connection-management)
   - [Virtual Host](#Virtual-Host)
   - [Dynamic routing](#Dynamic-routing)
   - [Common Gateway Interface](#Common-Gateway-Interface)
   - [Session Management](#Session-Management)
   - [Cookies](#Cookies)


---
# Description:
Webserv is a non-blocking, single-threaded HTTP server that handles client requests and returns appropriate responses based on a customizable configuration. It is designed to efficiently manage multiple connections using I/O multiplexing.

The goal of this project is to provide a deeper understanding of low-level networking concepts, including `sockets`, `TCP/IP`, `HTTP`, and `server architecture`.

---
# Instructions:
### Build:
You can build webserv using the make command just like this:
```bash
make
```
>[!NOTE]
> Note: If needed, update the `TMP` variable in the Makefile to match your desired path for temporary files on your system.
### Run:
To run the server you can use this command:
```bash
./webserv [filename].conf
```

### Config file:
Below is a basic example of a configuration file. Each directive will be explained in detail in the configuration section.

```
server{
    method GET
    listen 127.0.0.1:5500
    root /[path]
    showdir [on/off]
    location /post_body{
        method POST
        root /[other path]
        upload on
        uploaddir /[path]
    }
}
```
---
# Resources:
### Documentation:
* The Linux Programming Interface (Michael Kerrisk).
* RFC 1945 - Hypertext Transfer Protocol -- HTTP/1.0: https://datatracker.ietf.org/doc/html/rfc1945
* RFC 2616 - Hypertext Transfer Protocol -- HTTP/1.1: https://datatracker.ietf.org/doc/html/rfc2616
* RFC 3875 - The Common Gateway Interface (CGI) Version 1.1: https://datatracker.ietf.org/doc/html/rfc3875
* Linux man pages.

### AI use
* Improving the clarity and structure of the `README`.
* Searching and identifying relevant documentation and learning resources.

---

# Decision chart:
The following diagram illustrates the request handling flow of the server, modeled as a state machine. It shows how each client connection progresses through different stages such as reading, parsing, processing, and responding.


[[View Decision Chart]](https://www.tldraw.com/f/UWqGh3walWACJnLdpEqaC?d=v-4913.-4149.12677.6689.page)

---
# Features:
### Configuration:
- Server Block: specifies how the server handles requests for a specific domain name. If domain name not specifed it will use the default server.
    ```
    Syntax: server { ... }
    Default: ___
    Context: ___
    ```
- Location Block: specifies how the server handles requests for a URL.
    ```
    Syntax: location path { ... }
    Default: ___
    Context: server, host
    ```
- Host Block: it likes a server block but host have a domain_name. The server uses the `Host` header from the request to select the matching host block.

    ```
    Syntax: host domain_name { ... }
    Default: ___
    Context: server
    ```
- Directives: are instructions that tell the server how to handle requests or how to behave. There are many directives, but we focus on the most important ones.
  - listen: defines the IP address and port number for binding socket.
    ```
    Syntax: listen IP:Port | IP | Port
    Default: 8000
    Context: server
    ```
  - cgi: Allows executing CGI scripts based on their file extension and associated executable.
    ```
    Syntax: cgi extention executable
    Default: ___
    Context: server, location
    ```
  - error_page: defines the URI that will be shown for the specified errors.
    ```
    Syntax: error_page status_code uri
    Default: ___
    Context: server, location
    ```
  - method: limits allowed HTTP methods.
    ```
    Syntax: method [3 methods] | [2 methods] | [one method]
    Default: GET
    Context: server, location
    ```
  - showdir: enables or disables the directory listing output.
    ```
    Syntax: showdir on | off
    Default: off
    Context: server, location
    ```
  - upload: enables or disables uploading file.
    ```
    Syntax: upload on | off
    Default: off
    Context: server, location
    ```
  - uploaddir: defines where uploads file.
    ```
    Syntax: uploaddir path
    Default: ___
    Context: server, location
    ```
  - root: specifies the root directory that will be used to search for a file.
    ```
    Syntax: root path
    Default: .
    Context: server, location
    ```
  - client_max_body_size: sets the maximum allowed size of the client request body.
    ```
    Syntax: client_max_body_size size
    Default: 1M
    Context: server, location
    ```
  - index: defines the files used as a default response when a directory is requested.
    ```
    Syntax: index file ...
    Default: ___
    Context: server, location
    ```
  - return: To redirect clients who request a specific location to a new page, you should use the return directive in the configuration file. This directive sends an HTTP redirect response to the client, instructing it to load a different URL.
    ```
    Syntax: return status_code url
    Default: 200 ___
    Context: server, location
    ```
  - delete_static_file: Enables deletion of static files. When this option is enabled, users are allowed to delete files within the configured root directory. Use with caution, as it permits removal of any file in that location and may pose a security risk if not properly restricted.
    ```
    Syntax: delete_static_file on | off
    Default: off
    Context: server, location
    ```
  - auth: Takes absolute paths to protected resources. The first path is the login page (used to collect user information and create a `session`). The other paths are protected pages. If a user does not have a valid `session`, they will be redirected to the login page.
    ```
    Syntax: auth absolute_path ...
    Default: ___
    Context: server, location
    ```
  - keyword: This specifies which request parameters are used to create the `session`. If not set, all parameters except `password` are used by default.

    ```
    Syntax: keyword username, nickname, ...
    Default: all excipt password
    Context: server, location
    ```
  - toDelete_session: This directive takes an absolute path. Accessing this path will delete the current session. Sessions are automatically deleted after a defined timeout.
    ```
    Syntax: toDelete_session absolute_path
    Default: delete.d
    Context: server, location
    ```
---

### Methods:
When a request is sent to the server, it is handled differently depending on the HTTP method specified in the request line:
```http
Method Path HTTP/version\r\n
```
The server supports the following methods: `GET`, `POST`, and `DELETE`.
#### GET:
The `GET` method is used to retrieve data from the server. It is the most common request type and is typically used to fetch static files such as HTML pages, images, or other resources.

If the requested file does not exist or is not accessible, the server returns an appropriate error response.

If the requested path is a directory, the server may return a directory listing depending on whether `showdir` is enabled.

Example:
```http
GET / HTTP/1.0
```
#### POST:
The `POST` method is used to send data to the server. It requires either a `Content-Length` header or `Transfer-Encoding` header, along with a request body.

In our implementation, `POST` is used to upload data that will be saved in the directory specified by `uploaddir`. If a filename is provided in the request path (e.g., `/upload/cat.png`), it is used directly. Otherwise, a random filename is generated, and the file extension is determined from the `Content-Type` header.

Examples:
```http
POST /upload/cat.png HTTP/1.0
content-length: [image size]

[image payload]
```
```http
POST /upload/cat.png HTTP/1.0
transfer-encoding: chunked

[image payload chunked]
```
#### DELETE:

The `DELETE` method is used to request the removal of a file from the server. It targets a specific resource identified by the request path.

If the file exists and permissions allow it, the server deletes it and returns an appropriate response. Otherwise, an error response is returned.

Example:
```http
DELETE /file.txt HTTP/1.0
```

---
### Connection management:
If the `Connection` header is present in the request, the server keeps the connection open instead of closing it immediately.

```http
Connection: keep-alive
```
If the client does not send any further requests for a certain period of time, the connection will be closed due to inactivity (timeout).
>[!NOTE]
>If an error occurs while processing a request, the connection is closed after sending the response, regardless of the `Connection` header. 

---
### Virtual Host:
The server supports virtual hosts, which are essentially minimal configuration defined through the `host` block.

The correct host is determined using the `Host` header. If none is specified, or if it does not match any configured host, the default server configuration is used.

```
Host: example.com
```

---

### Dynamic routing:
Dynamic routing allows the server to apply different configurations based on the request path.

If a request path matches a defined prefix in a `location` block, the corresponding configuration is used.

---

### CGI (Common Gateway Interface)

CGI is a standardized protocol that enables web servers to execute external scripts or programs.

When a request path matches a configured extension, the server uses the `cgi` directive to execute the corresponding script.

If the CGI script fails during execution, the server returns a **`500 Internal Server Error`**.

If the server cannot properly communicate with the CGI process or receives an invalid response, it returns a **`502 Bad Gateway`**.

---
### Session Management

`session management` allows web servers to track user state across stateless HTTP requests, maintaining authentication and user-specific data.

These are the functionalities we provide:

* Authentication-based access control using the `auth` directive
* Automatic redirection to the login page for unauthenticated users
* Configurable session creation using the `keyword` directive, based on request parameters
* Manual session deletion via the `toDelete_session` directive
* Automatic session expiration after a timeout

---

### Cookies

`Cookies` allow the server to store data on the client side that is resent with subsequent requests. 

The following functionalities are provided:

* Support for HTTP Cookie headers in client requests
* Automatic generation of cookies when creating a session
* Storage of a session ID inside cookies for client identification
* Inclusion of a Max-Age attribute to control cookie lifetime
* Automatic reuse of cookies by the client in subsequent requests to maintain session state
