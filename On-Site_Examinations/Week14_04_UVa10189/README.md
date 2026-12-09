# Code Review Report: UVa 10189 - Minesweeper

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 10189
- **Problem Title:** Minesweeper
- **Problem Link:** https://onlinejudge.org/external/101/10189.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期缺少二維邊界防護與組間空行控制的未完成草稿與最終完整 AC 版本）
- **Source Code (Final/Accepted):** [src/UVa10189.cpp](src/UVa10189.cpp)
- **Review Date:** 2026-12-08

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 多組測試資料（地雷區），每組第一行包含兩個整數 $n$ 與 $m$ （ $0 < n, m \le 100$ ），分別代表地雷區的列數（Rows）與行數（Columns）。接下來的 $n$ 行中，每行包含 $m$ 個字元，其中 `'*'` 代表地雷，`'.'` 代表安全空地。當讀取到 `n = 0` 且 `m = 0` 時代表輸入結束，不需處理或輸出。
- **預期輸出是什麼？（What is the expected output?）**
  - 針對第 $x$ 組地雷區（從 `1` 開始編號），第一行輸出 `Field #x:` ；接下來的 $n$ 行中，每行輸出 $m$ 個字元：若該格原本是地雷 `'*'` 則維持輸出 `'*'` ；若該格原本是安全空地 `'.'` ，則輸出與其相鄰的八個方向（上、下、左、右及四個對角線）中地雷的總數量（介於 `0` 到 `8` 之間的整數）。
  - 相鄰兩組地雷區的輸出之間必須隔一個空行，但第一組之前與最後一組之後均不可多印空行。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 終止條件為 `n == 0 && m == 0` ，需用 `while (cin >> n >> m && (n || m))` 判斷。
  - 在地雷區邊界與四個角落的格子，其八方位鄰居部分會超出 `[0, n - 1] x [0, m - 1]` 範圍，必須先檢查邊界合法性才能存取網格字元。
  - 組與組之間需隔一個空行，但最後一組輸出結束後不能有尾隨空行（否則可能造成 Presentation Error 或 Wrong Answer）。
- **核心解決任務？（What is the core task you must solve?）**
  - 讀入 $n \times m$ 二維字元網格，保留所有 `'*'` 位置並為每個 `'.'` 計算八方位地雷數，依指定標題與組間空行格式輸出。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 處理二維網格八方位鄰居統計最標準且不易漏掉方向的方法，是建立兩個長度為 `8` 的方向位移陣列 `dx[8]` 與 `dy[8]` ，分別列出上下左右與四個斜角的座標偏移量；掃描每個格子 `(i, j)` 時，若是 `'*'` 就直接印出 `'*'` ，否則用迴圈跑完 `d = 0..7` 累加合法鄰居中的地雷個數。
- **一開始注意到的困難、風險或模糊之處？**
  - 需要注意三個關鍵細節：第一，在存取 `s[ni][nj]` 之前，必須先完成四個邊界條件 `ni >= 0 && ni < n && nj >= 0 && nj < m` 的短路檢查（Short-circuit evaluation），防止邊緣格子存取越界記憶體；第二，每組標題為 `Field #x:` （注意 `#` 號與冒號後無空格）；第三，使用 `if (field > 1) cout << "\n";` 在輸出第二組及之後的標題前印出空行，就能精準保證只在組間空一行、結尾不多印空行。
- **為什麼最初的草稿尚未完整？**
  - 未檢查 `ni, nj` 邊界或將空行無條件印在每組結尾的草稿，會導致陣列越界錯誤（Runtime Error / WA）或結尾多出空行。

### Final Strategy
- **最終採用什麼方法？**
  - 定義方向向量 `dx[8] = { -1,-1,-1,0,0,1,1,1 }` 與 `dy[8] = { -1,0,1,-1,1,-1,0,1 }` ，並維護場地編號 `int field = 1;` ；透過 `while (cin >> n >> m && (n || m))` 讀入地雷區大小：
    1. 若 `field > 1` ，先輸出一行空行 `cout << "\n";` 。
    2. 輸出 `cout << "Field #" << field++ << ":\n";` 並將 $n$ 列字串讀入 `vector<string> s(n)` 。
    3. 雙層迴圈走訪每個座標 `(i, j)` ：若 `s[i][j] == '*'` 直接輸出 `'*'` ；否則以 `d = 0..7` 計算新座標 `(ni, nj)` ，確認 `ni >= 0 && ni < n && nj >= 0 && nj < m && s[ni][nj] == '*'` 時將 `cnt++` ，最後輸出 `cnt` 。
- **為什麼這個方法有效？**
  - `dx, dy` 方向表完整涵蓋所有八個相鄰方位且無重複遺漏；C++ `&&` 運算子的左至右短路求值確保 `ni, nj` 越界時絕對不會執行 `s[ni][nj]` 讀取；`if (field > 1)` 前置空行控制完美符合組間分隔格式，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 最小地雷區 $1 \times 1$ （單一 `'*'` 輸出 `'*'` ；單一 `'.'` 輸出 `'0'` ）、四個角落與邊緣格子的鄰居越界過濾、完全無地雷的地雷區（全輸出 `'0'` ）、全為地雷的地雷區（全輸出 `'*'` ），以及多組測資間的空行分隔與 `0 0` 終止條件。

### Complexity Analysis
- **Time Complexity:** 每組測資 $O(n \cdot m)$ （每個格子最多檢查 $8$ 個鄰居），總計 $T$ 組測資為 $O(\sum n \cdot m)$ 。
- **Space Complexity:** $O(n \cdot m)$ ，使用 `vector<string> s(n)` 儲存當前 $n \times m$ 地雷區網格。
- **Explanation:** 在 $n, m \le 100$ 的限制下，每組最多 $10,000$ 格、至多 $80,000$ 次鄰居檢查，執行時間在毫秒級別內完成。

---

## 4. Pseudocode
```text
START
1. 初始化場地編號 field = 1
2. 定義八方位偏移陣列 dx[8], dy[8]
3. WHILE 成功讀取 n, m 且 (n != 0 OR m != 0):
4.     IF field > 1 THEN
5.         輸出一個空行
6.     END IF
7.     輸出 "Field #" + field + ":" 並換行，然後 field = field + 1
8.     讀入 n 列長度為 m 的字串存入網格 s
9.     FOR i = 0 TO n - 1:
10.        FOR j = 0 TO m - 1:
11.            IF s[i][j] == '*' THEN
12.                輸出 '*'
13.            ELSE
14.                初始化 cnt = 0
15.                FOR d = 0 TO 7:
16.                    ni = i + dx[d], nj = j + dy[d]
17.                    IF 0 <= ni < n AND 0 <= nj < m AND s[ni][nj] == '*' THEN
18.                        cnt = cnt + 1
19.                    END IF
20.                END FOR
21.                輸出 cnt
22.            END IF
23.        END FOR
24.        輸出換行符號
25.    END FOR
26. END WHILE
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期缺少邊界檢查與前置空行控制的草稿)
```cpp
#include <iostream>
#include <vector>
using namespace std;

// 撰寫過程中的未完成草稿：未檢查鄰居座標 (ni, nj) 是否越界，且在每組結尾無條件多印空行
int main() {
    int n, m, field = 1;
    int dx[8] = { -1,-1,-1,0,0,1,1,1 };
    int dy[8] = { -1,0,1,-1,1,-1,0,1 };
    while (cin >> n >> m && (n || m)) {
        vector<string> s(n);
        cout << "Field #" << field++ << ":\n";
        for (int i = 0; i < n; i++) cin >> s[i];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (s[i][j] == '*') cout << '*';
                else {
                    int cnt = 0;
                    for (int d = 0; d < 8; d++) {
                        if (s[i + dx[d]][j + dy[d]] == '*') cnt++; // 邊界格子會發生陣列越界存取
                    }
                    cout << cnt;
                }
            }
            cout << "\n";
        }
        cout << "\n"; // 最後一組結尾會多出一個空行
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿在計算 `s[i + dx[d]][j + dy[d]]` 時未檢查座標是否落在 `[0, n - 1]` 與 `[0, m - 1]` 內，會造成記憶體越界錯誤；同時將組間空行印在每組結尾會使最後一組多出尾隨空行；補上四邊界檢查與 `if (field > 1) cout << "\n";` 後首次提交即通過評測。

### Correct Code (First Submission Accepted)
```cpp
#include <iostream>
#include<vector>
using namespace std;
int main()
{
    int n, m, field = 1;
    int dx[8] = { -1,-1,-1,0,0,1,1,1 };
    int dy[8] = { -1,0,1,-1,1,-1,0,1 };
    while (cin >> n >> m && (n || m)) {
        if (field > 1)cout << "\n";
        vector<string> s(n);
        cout << "Field #" << field++ << ":\n";
        for (int i = 0; i < n; i++)cin >> s[i];

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (s[i][j] == '*') {
                    cout << '*';
                }
                else {
                    int cnt = 0;
                    for (int d = 0; d < 8; d++) {
                        int ni = i + dx[d], nj = j + dy[d];
                        if (ni >= 0 && ni < n && nj >= 0 && nj < m && s[ni][nj] == '*') {
                            cnt++;
                        }
                    }
                    cout << cnt;
                }
            }
            cout << "\n";
        }
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 透過 `dx[8], dy[8]` 精確枚舉八方位相鄰格，並以 `ni >= 0 && ni < n && nj >= 0 && nj < m` 保障陣列索引安全性；搭配 `if (field > 1) cout << "\n";` 在第二組起的場地標題前輸出分隔空行，首次提交即通過 UVa 官方評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `4 4` / `*...` / `....` / `.*..` / `....` / `3 5` / `**...` / `.....` / `.*...` / `0 0` | `Field #1:` / `*100` / `2210` / `1*10` / `1110` / （空行） / `Field #2:` / `**100` / `33200` / `1*100` | 與預期輸出完全一致 | 驗證官方範例兩組地雷區的八方位計數與組間單一空行格式 |
| **Boundary case** | `1 1` / `*` / `1 1` / `.` / `0 0` | `Field #1:` / `*` / （空行） / `Field #2:` / `0` | 與預期輸出完全一致 | 測試最小 $1 \times 1$ 地雷區（四面皆越界）的邊界安全性 |
| **Edge case** | `2 2` / `**` / `**` / `2 2` / `..` / `..` / `0 0` | `Field #1:` / `**` / `**` / （空行） / `Field #2:` / `00` / `00` | 與預期輸出完全一致 | 測試全地雷網格與全安全網格的輸出正確性 |
| **Stress case** | 多組 $100 \times 100$ 滿載地雷區測資 | 全部場地計數與空行精確無誤 | Accepted | 驗證 $n, m = 100$ 上限下的雙層網格掃描效能 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交至 UVa Online Judge 即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | 未驗證鄰居座標 `(ni, nj)` 合法性 | 透過 `ni >= 0 && ni < n && nj >= 0 && nj < m` 完整檢查邊界 |
| **Edge Cases** | 邊界與角落格子會發生越界讀取；最後一組多印空行 | 安全處理 $1 \times 1$ 至 $100 \times 100$ 所有邊界且結尾無多餘空行 |
| **Output Handling** | 結尾尾隨空行可能造成格式錯誤 | 使用 `if (field > 1) cout << "\n";` 精準控制組間空行 |
| **Complexity** | $O(\sum n \cdot m)$ （含越界風險） | $O(\sum n \cdot m)$ 時間、 $O(n \cdot m)$ 空間 |
| **Code Quality** | 缺少邊界防線與前置空行控制 | 方向向量清晰、短路邊界防護嚴謹、一次通過評測 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 在處理二維網格鄰居統計時，直接採用 `dx[8]` 、 `dy[8]` 方向陣列配合標準四邊界檢查 `ni >= 0 && ni < n && nj >= 0 && nj < m` ，避免手動展開 8 個 `if` 造成的漏寫或索引筆誤；同時用 `if (field > 1) cout << "\n";` 在輸出下一組標題前印空行，徹底杜絕多組測資結尾多印空行的常見格式問題。
- **學到的教訓（Lesson learned）：** 凡是遇到「輸出各組之間隔一個空行、但結尾不印空行」的多組測資題目，在迴圈開頭用 `if (case_num > 1) cout << "\n";` 是最安全且不會出錯的寫法；而二維網格題永遠搭配 `dx, dy` 方向陣列與邊界判斷模板。
- **下一步行動（Next action）：** 未來解二維網格搜尋、迷宮模擬或周圍狀態統計題時，固定套用 `vector<string>` + `dx, dy` 方向陣列 + 四邊界檢查 + `if (field > 1)` 組間空行控制的標準架構。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 10189 - Minesweeper | Gemini | 協助將一次 AC 的八方位方向向量邏輯、邊界防護與組間空行控制整理成標準報告格式 | 親自獨立撰寫 C++ 程式碼並於首次提交即通過 UVa Online Judge Accepted 評測 |

---
