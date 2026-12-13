# GaggiMate web container

The `release` image follows the release branch. The `feature` image follows
`feature/LillyGoS3Long`. Use the image that matches the firmware on your display.

Run the container on a server that can reach the GaggiMate display over your LAN.
Set `GAGGIMATE_HOST` to the display's IP or DNS hostname, optionally with a port.

```sh
docker run -d --name gaggimate-web --restart unless-stopped \
  -e GAGGIMATE_HOST=192.168.1.50 \
  -p 127.0.0.1:8080:80 \
  ghcr.io/kmalechkanov/gaggimate-web:release
```

Open port 8080 locally or put the container behind your server's authenticated
reverse proxy. If you use an outer proxy, enable WebSocket upgrade forwarding.
The page assets come from the container. Requests to `/api/` and `/ws` still go
to the display. Keep the machine controls on a trusted network.

To build locally, run this from the repository root.

```sh
docker build -f web/docker/Dockerfile -t gaggimate-web web
```
