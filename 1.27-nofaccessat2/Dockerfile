FROM golang:1.27-alpine
COPY disable_faccessat2.patch /tmp/disable_faccessat2.patch
COPY faccessat2-test.c /tmp/faccessat2-test.c
RUN set -eux; \
    apk add --no-cache --virtual .build-deps gcc make patch git alpine-sdk coreutils cmake sudo && \
    mkdir -p /var/cache/distfiles && \
    chmod a+w /var/cache/distfiles && \
    git clone --depth 1 --branch "v$(cat /etc/alpine-release)" git://git.alpinelinux.org/aports /tmp/aports && \
    cd /tmp/aports/main/musl && \
    mv /tmp/disable_faccessat2.patch /tmp/aports/main/musl/ && \
    adduser -G abuild -g "Alpine Package Builder" -s /bin/ash -D builder && \
    echo "builder ALL=(ALL) NOPASSWD:ALL" >> /etc/sudoers && \
    chown -R builder:abuild /tmp/aports && \
    mirror="https://distfiles.alpinelinux.org/distfiles/v$(cut -d. -f1,2 /etc/alpine-release)" && \
    sudo -u builder env DISTFILES_MIRROR="$mirror" abuild fetch && \
    sed -i -E 's/\thandle-aux-at_base.patch/\thandle-aux-at_base.patch\n\tdisable_faccessat2.patch/' APKBUILD && \
    sudo -u builder sh -c 'abuild checksum && abuild-keygen -ain && abuild -r' && \
    apk add --no-cache --no-network /home/builder/.local/share/abuild/main/*/musl-[0-9]*.apk /home/builder/.local/share/abuild/main/*/musl-dev-*.apk && \
    rm "/etc/apk/keys/$(basename /home/builder/.config/abuild/*.rsa.pub)" && \
    gcc /tmp/faccessat2-test.c -o /tmp/faccessat2-test && /tmp/faccessat2-test && \
    sudo -u builder sh -c 'abuild clean && abuild cleancache' && \
    apk del --no-network .build-deps && \
    deluser builder && \
    rm -rf /tmp/faccessat2-test /tmp/faccessat2-test.c /home/builder /var/cache/distfiles /tmp/aports
RUN set -eux; \
    apk add --no-cache bash make git gcc libc-dev jq curl dumb-init mailcap tzdata && \
    go install github.com/go-delve/delve/cmd/dlv@latest && \
	go install github.com/air-verse/air@v1.61.5 && \
	go install github.com/jstemmer/go-junit-report@latest && \
    go install gotest.tools/gotestsum@latest && \
    chmod -R 777 "$GOPATH" && \
    curl -L https://github.com/tobni/merge-junit/releases/download/v0.2.1/merge-junit-v0.2.1-x86_64-unknown-linux-musl.tar.gz | tar -xz && \
    mv ./merge-junit-v0.2.1-x86_64-unknown-linux-musl/merge-junit /usr/bin/merge-junit && \
    rm -rf /merge-junit-v0.2.1-x86_64-unknown-linux-musl
WORKDIR /
ENTRYPOINT ["/usr/bin/dumb-init", "--"]
