# C 語言上機實作:成績分析器 → GitHub → Render 上線

你要用 C 完成一個「成績分析器」。用到的觀念包括運算、分支、迴圈、陣列、泡沫排序、傳值與傳址。
完成後放到 GitHub,讓 GitHub 自動測試;再用 Render 部署成**任何人都能打開的網頁**。

```
你 + AI(Vibe Coding) ──寫 C──▶ GitHub(版本控制 + 自動測試) ──自動部署──▶ Render(公開網址)
```

## 你只需要改兩個檔案

| 檔案 | 要做的事 |
|---|---|
| `src/grade.h` | 把 `AUTHOR` 改成你的學號、姓名 |
| `src/grade.c` | 完成每個 `TODO` 函式 |
| `PROMPTS.md` | 記錄你給 AI 的 Prompt,並用自己的話解釋程式 |

其他檔案(`main.c`、`server.py`、`Dockerfile`、測試)是老師提供的,**不要修改**。

## 關卡

| 關卡 | 函式 | 觀念 |
|---|---|---|
| L1 | `sum_scores`、`average` | 運算、迴圈、整數除法陷阱 |
| L2 | `grade_letter` | if / else if 分支 |
| L3 | `count_pass`、`min_max` | 陣列走訪、**傳址帶回兩個結果** |
| L4 | `swap`(對照 `swap_by_value`) | **傳值 vs 傳址** |
| L5 | `bubble_sort` | 泡沫排序(必須呼叫 `swap`) |

---

## 步驟 0:帳號準備(課前完成)
1. 註冊 [GitHub](https://github.com)。建議用學校信箱申請 [GitHub Education](https://education.github.com/),可以免費使用 Copilot。
2. 註冊 [Render](https://render.com):選 **Sign in with GitHub**,不需要信用卡。

## 步驟 1:建立你自己的 repo
1. 在本頁右上角按 **Use this template → Create a new repository**。
2. Repository name 設為 `c-lab-你的學號`,選 **Public**,然後建立。

## 步驟 2:開啟雲端開發環境(不用在電腦上安裝任何東西)
1. 在你的 repo 頁面按 **Code → Codespaces → Create codespace on main**。
2. 等瀏覽器開出 VS Code,在下方 Terminal 輸入:
   ```bash
   make test     # 看目前通過幾關(一開始幾乎全部 FAIL)
   make run      # 用範例輸入執行主程式
   ```
3. 先修改 `src/grade.h` 的 `AUTHOR`。

## 步驟 3:Vibe Coding,一次一關
1. 打開 `src/grade.c`,從 L1 開始做。
2. 可以請 AI(Copilot Chat、ChatGPT、Claude 等)幫忙。好的 Prompt 範例:
   > 我在學 C 語言,請幫我完成 `double average(int sum, int n)`。n 為 0 時回傳 0.0。
   > 請說明為什麼要寫 `(double)`,**不要使用我還沒學過的語法**。
3. 每過一關就做三件事:
   - 執行 `make test`,確認這一關全部 PASS
   - 在 `PROMPTS.md` 寫一筆紀錄
   - Commit(可以在左側 Source Control 圖示操作,也可以用指令):
     ```bash
     git add -A
     git commit -m "L1: sum_scores 與 average"
     git push
     ```
4. 到 GitHub repo 的 **Actions** 分頁,看自動測試是綠勾 ✅ 還是紅叉 ❌。

> ⚠️ 不要整份檔案一次丟給 AI 完成。老師會檢查 commit 紀錄,**每一關應該各有一個 commit**。

## 步驟 4:部署到 Render
1. 登入 Render,按 **+ New → Web Service**。
2. 選擇你的 `c-lab-你的學號` repo(第一次使用要授權 Render 讀取 GitHub)。
3. 設定:
   - **Language / Runtime**:`Docker`(Render 會自動偵測到 Dockerfile)
   - **Instance Type**:`Free`
4. 按 **Deploy**,等待 3–5 分鐘。Logs 出現 `Listening on ...` 就是部署成功。
5. 打開頁面上方的網址 `https://xxxx.onrender.com`,輸入分數試試看。
6. 之後每次 `git push`,Render 都會**自動重新部署**。

> 部署失敗?打開 Render 的 **Logs**,通常是 gcc 編譯錯誤,錯誤訊息裡會寫出哪一行出錯。
> 免費方案閒置 15 分鐘後會休眠,第一次打開需要等約 1 分鐘,這是正常的。

## 步驟 5:繳交(iClass)
1. GitHub repo 網址
2. Render 網址
3. 在你的 Render 網頁輸入 `6 100 0 59 60 89 90` 的結果截圖

## 評分

| 項目 | 比例 |
|---|---|
| 自動測試通過數(18 項) | 50% |
| Render 網頁可正常運作,且顯示自己的學號 | 15% |
| Commit 紀錄(每關各一個 commit,訊息清楚) | 10% |
| `PROMPTS.md` 紀錄與反思題 | 15% |
| 課堂抽問:隨機指一行程式請你解釋 | 10% |

## 本機也想跑?(選用)
需要 gcc 和 Python 3:
```bash
make test
make grade_app && python3 server.py   # 打開 http://localhost:10000
```
