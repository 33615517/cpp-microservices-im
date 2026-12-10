FROM elasticsearch:7.17.21

# 可复用本地下载包，否则从 IK 项目的发布地址下载同一版本。
RUN --mount=type=bind,target=/build \
    if [ -f /build/analysis-ik-7.17.21.zip ]; then \
        cp /build/analysis-ik-7.17.21.zip /tmp/analysis-ik.zip; \
    else \
        curl -fsSL --retry 2 --max-time 180 \
            https://get.infini.cloud/elasticsearch/analysis-ik/7.17.21 \
            -o /tmp/analysis-ik.zip; \
    fi \
    && echo '0a7736dc28fb25fa53d342939070828f7588a89a81e0cac236f2b25d708e0469  /tmp/analysis-ik.zip' | sha256sum -c - \
    && bin/elasticsearch-plugin install --batch file:///tmp/analysis-ik.zip \
    && rm /tmp/analysis-ik.zip
