# Code Review Report: UVa 10038 - Jolly Jumpers

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 10038
- **Problem Title:** Jolly Jumpers
- **Problem Link:** https://onlinejudge.org/external/100/10038.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期未處理 $n = 1$ 邊界與未檢查重複差值的未完成草稿與最終排序驗證 AC 版本）
- **Source Code (Final/Accepted):** [src/UVa10038.cpp](src/UVa10038.cpp)
- **Review Date:** 2026-12-08

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 多行測試資料，持續讀取直到檔案結尾（EOF）。每一行的第一個正整數為 $n$ （ $1 \le n \le 3000$ ），代表該數列的元素個數；緊接著在同一行有 $n$ 個整數（可能為正整數、負整數或 $0$ ）。
- **預期輸出是什麼？（What is the expected output?）**
  - 針對每一組數列，判斷它是否為 **Jolly Jumper** ：若是則輸出 `Jolly` ，否則輸出 `Not jolly` （注意大小寫與空格）。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 長度為 $n$ 的整數數列若要成為 Jolly Jumper，其相鄰兩元素之差的絕對值（共 $n - 1$ 個差值： $\vert{}s[1] - s[0]\vert{}, \vert{}s[2] - s[1]\vert{}, \dots, \vert{}s[n - 1] - s[n - 2]\vert{}$ ）在重新排列後，必須**恰好涵蓋 $1$ 到 $n - 1$ 的每一個整數各一次**。
  - 特別規定：任何只包含 **1 個整數**的數列（即 $n = 1$ ）一律視為 `Jolly` 。
  - 數列元素可以是負數（例如 `-4` 與 `-2` ），差值也可能出現重複數字（例如兩個差值皆為 `2` ）或超出 `[1, n - 1]` 範圍，只要不滿足 $1 \sim n - 1$ 完整排列即為 `Not jolly` 。
- **核心解決任務？（What is the core task you must solve?）**
  - 計算數列中 $n - 1$ 組相鄰元素的絕對差值，排序後驗證這些差值是否嚴格等於 $1, 2, \dots, n - 1$ 並輸出對應結果。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 題目要求 $n - 1$ 個相鄰絕對差值「恰好包含 $1$ 到 $n - 1$ 的所有整數」，最直觀且不易漏判重複差值的方法，就是把這 $n - 1$ 個差值存進陣列後由小到大排序（ `std::sort` ），再逐一檢查排序後的第 $i$ 個差值是否嚴格等於 $i$ （ $1 \le i \le n - 1$ ）。
- **一開始注意到的困難、風險或模糊之處？**
  - 有兩個關鍵細節需要注意：第一，若把 `n - 1` 個差值放進 `vector<int> s1(n)` 的索引 `1` 到 `n - 1` （讓 `s1[0]` 維持初始化預設值 `0` ），因為所有絕對差值 `abs(...)` 都 $\ge 0$ ，排序後 `s1[0]` 必定留在索引 `0` ，後面的 `s1[1..n-1]` 就能直接與索引 `i` （ `1` 至 `n - 1` ）一對一比對，省去 `i + 1` 的索引偏移換算；第二，當 $n = 1$ 時，迴圈 `for (int i = 1; i < n; i++)` 不會執行，`ok` 保持 `true` 並直接輸出 `Jolly` ，完全符合題目特例規定。
- **為什麼最初的草稿尚未完整？**
  - 僅檢查差值是否落在 `1 <= diff <= n - 1` 範圍內而未排序去重的草稿，會把含有重複差值（如差值為 `{1, 1, 2}` ）的數列誤判為 `Jolly` 。

### Final Strategy
- **最終採用什麼方法？**
  - 使用 `while (cin >> n)` 讀取每組數列長度直到 EOF；宣告 `vector<int> s(n)` 讀入數列元素，並宣告 `vector<int> s1(n)` （全初始化為 `0` ）；透過 `for (int i = 1; i < n; i++)` 計算 `s1[i] = abs(s[i] - s[i - 1])` ，接著呼叫 `sort(s1.begin(), s1.end());` ，再以迴圈 `for (int i = 1; i < n; i++)` 驗證是否每個位置皆滿足 `s1[i] == i` ，若有任何一格不相等則設 `ok = false` 並 `break` ，最後依 `ok` 輸出 `"Jolly\n"` 或 `"Not jolly\n"` 。
- **為什麼這個方法有效？**
  - 由於所有絕對差值皆為非負整數且 `s1[0] = 0` ，排序後 `s1[0]` 恆為最小值 `0` 並固定於位置 `0` ；因此 `s1[1..n-1]` 嚴格等於 `1..n-1` 是「這 $n - 1$ 個差值恰好為 $\{1, 2, \dots, n - 1\}$ 的一個排列」的充要條件，同時自然處理了 $n = 1$ 與負數元素情況，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 單一元素數列（ $n = 1$ ，輸出 `Jolly` ）、包含負整數與 `0` 的數列（如 `5 1 4 2 -1 6` ，差值為 `3, 2, 3, 7` 輸出 `Not jolly` ）、差值皆在 `[1, n - 1]` 內但有重複數字（如 `4 1 2 4 3` ，差值為 `1, 2, 1` 輸出 `Not jolly` ），以及差值為 `0` （相鄰兩數相等，導致 `s1[1] == 0 != 1` 而判為 `Not jolly` ）。

### Complexity Analysis
- **Time Complexity:** 每組測資 $O(n \log n)$ ，總計 $T$ 組測資為 $O(T \cdot n \log n)$ （ $n \le 3000$ ）。
- **Space Complexity:** $O(n)$ ，使用兩個長度為 $n$ 的 `vector<int>` 儲存原始數列與相鄰絕對差值。
- **Explanation:** 在 $n \le 3000$ 的規模下，`std::sort` 僅需約 $3000 \log_2 3000 \approx 3.5 \times 10^4$ 次比較，執行速度極快且不會發生整數溢位。

---

## 4. Pseudocode
```text
START
1. WHILE 成功讀取數列長度 n (直到 EOF):
2.     宣告長度為 n 的整數陣列 s 並讀入 n 個整數
3.     宣告長度為 n 的差值陣列 s1 (初始化全為 0)
4.     FOR i = 1 TO n - 1:
5.         s1[i] = abs(s[i] - s[i - 1])
6.     END FOR
7.     將 s1[0..n-1] 由小到大排序
8.     初始化 ok = true
9.     FOR i = 1 TO n - 1:
10.        IF s1[i] != i THEN
11.            ok = false
12.            BREAK
13.        END IF
14.    END FOR
15.    IF ok == true THEN
16.        輸出 "Jolly" 並換行
17.    ELSE
18.        輸出 "Not jolly" 並換行
19.    END IF
20. END WHILE
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期僅檢查差值上下界而未檢查重複值的草稿)
```cpp
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// 撰寫過程中的未完成草稿：僅檢查每個差值是否介於 1 到 n-1，未排序或統計是否重複，會誤判重複差值測資
int main() {
    int n;
    while (cin >> n) {
        vector<int> s(n);
        for (int i = 0; i < n; i++) cin >> s[i];
        bool ok = true;
        for (int i = 1; i < n; i++) {
            int diff = abs(s[i] - s[i - 1]);
            if (diff < 1 || diff >= n) ok = false; // 無法偵測差值重複（如 {1, 1, 2}）
        }
        cout << (ok ? "Jolly\n" : "Not jolly\n");
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿沒有驗證 $1$ 到 $n - 1$ 的每個整數是否**恰好出現一次**，遇到如 `4 1 2 4 3` （差值為 `1, 2, 1` ）時會錯誤輸出 `Jolly` ；改為將差值存入 `s1` 排序並逐一比對 `s1[i] == i` 後首次提交即通過評測。

### Correct Code (First Submission Accepted)
```cpp
#include <iostream>
#include<vector>
#include<cmath>
#include<algorithm>

using namespace std;
int main()
{
    int n;
    while (cin >> n) {
        vector<int>s(n);
        vector<int>s1(n);
        for (int i = 0; i < n; i++) {
            cin >> s[i];
        }
        for (int i = 1; i < n; i++) {
            int ans = abs(s[i] - s[i - 1]);
            s1[i] = ans;
        }
        sort(s1.begin(), s1.end());
        bool ok = true;
        for (int i = 1; i < n; i++) {
            if (s1[i] != i) {
                ok = false;
                break;
            }
        }
        if (!ok) {
            cout << "Not jolly\n";
        }
        else {
            cout << "Jolly\n";
        }
        ok = true;
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 透過 `s1(n)` 保留 `s1[0] = 0` 作為哨兵位置並填入 $n - 1$ 個非負絕對差值，排序後 `s1[1..n-1]` 與 `1..n-1` 逐項相等即等價於差值集合構成 $\{1, 2, \dots, n - 1\}$ 的完整排列，且 $n = 1$ 時自動通過檢驗，首次提交即通過 UVa 官方評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `4 1 4 2 3` / `5 1 4 2 -1 6` | `Jolly` / `Not jolly` | `Jolly` / `Not jolly` | 驗證官方範例的正負整數數列、絕對差值計算與大小寫輸出格式 |
| **Boundary case** | `1 99` / `2 5 6` / `2 5 5` | `Jolly` / `Jolly` / `Not jolly` | `Jolly` / `Jolly` / `Not jolly` | 測試單元素邊界 $n = 1$ 、最小有效差值 $n = 2$ 與相鄰相等差值為 `0` |
| **Edge case** | `4 1 2 4 3` / `4 -10 -7 -9 -8` | `Not jolly` / `Jolly` | `Not jolly` / `Jolly` | 測試差值落於 `[1, n-1]` 但出現重複（ `{1, 2, 1}` ）以及全負數序列 |
| **Stress case** | 多組接近 $n = 3000$ 上限之數列測資 | 皆在毫秒內精確輸出結果 | Accepted | 驗證 $n = 3000$ 上限下 `std::sort` 與線性比對的效能與穩定性 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交至 UVa Online Judge 即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | 僅檢查差值範圍 `1 <= diff < n` | 將所有差值存入 `s1` 排序後逐一驗證 `s1[i] == i` |
| **Edge Cases** | 無法過濾重複差值（如 `{1, 2, 1}` ） | 完整處理 $n = 1$ 、重複差值、差值為 `0` 與負整數元素 |
| **Output Handling** | 重複差值測資誤輸出 `Jolly` | 嚴格輸出 `Jolly` 或 `Not jolly` |
| **Complexity** | $O(n)$ （邏輯不完整） | $O(T \cdot n \log n)$ 時間、 $O(n)$ 空間 |
| **Code Quality** | 缺少排列唯一性驗證 | 善用 `s1[0] = 0` 對齊 1-indexed 差值、提早 `break` 、一次過關 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 利用 `vector<int> s1(n)` 預設全為 `0` 的特性，把 $n - 1$ 個非負絕對差值放在 `s1[1..n-1]` ，排序後 `s1[0]` 依然留在第 `0` 格，讓後面的索引 `i` 剛好與期望差值 `i` （ `1` 到 `n - 1` ）完全對齊，既不需要額外開布林標記陣列，也天然處理了 $n = 1$ 的特例。
- **學到的教訓（Lesson learned）：** 當題目要求「 $k$ 個數值恰好為 $1$ 到 $k$ 的排列」時，將所有數值排序後逐項檢查 `a[i] == i` （搭配 `0` 哨兵對齊 1-indexed）是最簡潔、最不會漏判重複或越界數值的通用驗證技巧。
- **下一步行動（Next action）：** 未來解排列驗證、差值序列或狀態模擬題時，延續 `vector` + `std::sort` + 索引對齊驗證的標準寫法。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 10038 - Jolly Jumpers | Gemini | 協助將一次 AC 的哨兵索引對齊排序驗證、重複差值邊界與複雜度分析整理成標準報告格式 | 親自獨立撰寫 C++ 程式碼並於首次提交即通過 UVa Online Judge Accepted 評測 |

---
