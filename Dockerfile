# Render 會依照這個檔案:安裝 gcc -> 編譯你的 C 程式 -> 啟動網頁伺服器
FROM python:3.12-slim

RUN apt-get update \
 && apt-get install -y --no-install-recommends gcc libc6-dev make \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

# 編譯失敗 = 部署失敗,Render 的 Logs 會顯示 gcc 的錯誤訊息
RUN make grade_app

ENV PORT=10000
EXPOSE 10000
CMD ["python3", "server.py"]
