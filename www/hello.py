import html
import os
from urllib.parse import parse_qs

name = parse_qs(os.environ.get("QUERY_STRING", "")).get("name", ["world"])[0]

print("Content-Type: text/html\r\n\r\n", end="")
print("<h1>Hello, " + html.escape(name) + "</h1>")
