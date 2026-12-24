# Code Review Report: UVa 11349 - Symmetric Matrix

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 11349
- **Problem Title:** Symmetric Matrix
- **Problem Link:** https://onlinejudge.org/external/113/11349.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期使用 `int` 型別且未檢查負數元素的未完成草稿與最終 `long long` 中心對稱 AC 版本）
- **Source Code (Final/Accepted):** [src/UVa11349.cpp](src/UVa11349.cpp)
- **Review Date:** 2026-12-08

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 第一行包含一個正整數 $T$ （ $T \le 300$ ），代表測試資料的組數。每組測資的第一行格式為 `N = n` （ $1 \le n \le 100$ ），代表接下來是一個 $n \times n$ 的方陣；隨後的 $n$ 行中，每行包含 $n$ 個以空格分隔的整數 $M_{i, j}$ （ $-2^{32} \le M_{i, j} \le 2^{32}$ ）。
- **預期輸出是什麼？（What is the expected output?）**
  - 針對第 $cs$ 組測資（從 `1` 開始編號），判斷該矩陣是否符合題目定義的對稱條件，並輸出對應結果：
    - 若符合：`Test #cs: Symmetric.`
    - 若不符合：`Test #cs: Non-symmetric.`
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 題目定義的「對稱矩陣（Symmetric Matrix）」必須同時滿足兩個條件：
    1. **非負性：** 矩陣中**所有元素皆必須是非負整數**（即 $M_{i, j} \ge 0$ ）。
    2. **中心點對稱：** 所有元素對於矩陣正中央對稱，即對於任意 $0 \le i, j < n$ ，皆滿足 $M_{i, j} = M_{n - 1 - i, n - 1 - j}$ （注意：這不是線性代數中的主對角線轉置對稱 $M_{i, j} = M_{j, i}$ ）。
  - 矩陣元素數值高達 $\pm 2^{32}$ ，超出 32 位元有號整數 `int` 範圍，必須使用 64 位元整數 `long long` 儲存。
- **核心解決任務？（What is the core task you must solve?）**
  - 解析 `N = c` 並讀入 $c \times c$ 的 `long long` 矩陣，檢查所有元素皆非負且滿足中心對稱關係 `m[i][j] == m[c - 1 - i][c - 1 - j]` ，再依指定格式輸出。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 讀入矩陣大小 `N = c` 時可以直接用兩個 `char` 變數 `a, b` 讀掉 `'N'` 與 `'='` ，再把整數 `c` 讀入；由於元素範圍達 $[-2^{32}, 2^{32}]$ ，因此配置 `vector<vector<long long>> m(c, vector<long long>(c))` ，並用布林旗標 `issym` 追蹤合法性。
- **一開始注意到的困難、風險或模糊之處？**
  - 本題有三個常見陷阱：第一，若誤用 `int` 儲存矩陣元素，遇到 $2^{32}$ 或 $-2^{32}$ 時會發生溢位；第二，題目的對稱定義是**中心點對稱** `m[i][j] == m[c - 1 - i][c - 1 - j]` 而非轉置對稱 `m[i][j] == m[j][i]` ；第三，即使矩陣完全滿足中心點對稱，只要包含任何一個**負數**（例如 `-1` ），依然必須判定為 `Non-symmetric.` 。
- **為什麼最初的草稿尚未完整？**
  - 使用 `int` 陣列且忽略非負性檢查（未判斷 `m[i][j] < 0` ）的草稿會在包含負數或超過 $2^{31} - 1$ 大數的測資中發生 Wrong Answer。

### Final Strategy
- **最終採用什麼方法？**
  - 讀取組數 `n` 後，透過 `for (int cs = 1; cs <= n; cs++)` 讀取 `char a, b; int c; cin >> a >> b >> c;` 並建立 `vector<vector<long long>> m(c, vector<long long>(c));` ；在讀入元素時同步檢查 `if (m[i][j] < 0) issym = false;` ；若讀完後 `issym` 仍為 `true` ，則進入雙層迴圈 `for (int i = 0; i < c && issym; i++)` 逐一檢查 `if (m[i][j] != m[c - 1 - i][c - 1 - j])` ，一旦不符立即設為 `false` 並 `break` ，最後依 `issym` 輸出 `"Test #" << cs << ": Symmetric.\n"` 或 `"Test #" << cs << ": Non-symmetric.\n"` 。
- **為什麼這個方法有效？**
  - `long long` 精準涵蓋 $[-2^{32}, 2^{32}]$ 全範圍無溢位；讀入階段直接排除負數，同時保持讀完該組矩陣全部元素以免影響下一組輸入流對齊；中心對稱條件 `m[i][j] == m[c - 1 - i][c - 1 - j]` 完全等價於題目定義，且外層迴圈加上 `&& issym` 提早剪枝，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - $1 \times 1$ 單元素矩陣（非負時為 `Symmetric.` 、為負時如 `[-5]` 為 `Non-symmetric.` ）、包含負數但中心對稱的矩陣（如 `[[-1, 2], [2, -1]]` 應為 `Non-symmetric.` ）、元素值為 $2^{32}$ 或 $-2^{32}$ 的 64 位元整數邊界，以及輸出字串 `Test #cs: Symmetric.` 的 `#` 號、冒號空格與句尾句點。

### Complexity Analysis
- **Time Complexity:** 每組測資 $O(c^2)$ ，總計 $T$ 組測資為 $O(\sum c^2)$ （ $c \le 100, T \le 300$ ）。
- **Space Complexity:** $O(c^2)$ ，使用 $c \times c$ 的 `vector<vector<long long>>` 儲存當前矩陣。
- **Explanation:** 在 $c \le 100$ 的限制下，每組最多 $10,000$ 個元素，讀入與對稱性檢查皆在毫秒內完成。

---

## 4. Pseudocode
```text
START
1. 讀取測資組數 n (若失敗則結束)
2. FOR cs = 1 TO n:
3.     讀取字元 a ('N'), b ('='), 與矩陣維度 c
4.     宣告 c x c 的 long long 二維陣列 m
5.     初始化 issym = true
6.     FOR i = 0 TO c - 1:
7.         FOR j = 0 TO c - 1:
8.             讀入 m[i][j]
9.             IF m[i][j] < 0 THEN issym = false
10.        END FOR
11.    END FOR
12.    FOR i = 0 TO c - 1 (且 issym == true):
13.        FOR j = 0 TO c - 1:
14.            IF m[i][j] != m[c - 1 - i][c - 1 - j] THEN
15.                issym = false
16.                BREAK
17.            END IF
18.        END FOR
19.    END FOR
20.    IF issym == true THEN
21.        輸出 "Test #" + cs + ": Symmetric." 並換行
22.    ELSE
23.        輸出 "Test #" + cs + ": Non-symmetric." 並換行
24.    END IF
25. END FOR
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期使用 `int` 且遺漏負數檢查的草稿)
```cpp
#include <iostream>
#include <vector>
using namespace std;

// 撰寫過程中的未完成草稿：使用 int 可能於 ±2^32 溢位，且未檢查元素是否小於 0
int main() {
    int n;
    cin >> n;
    for (int cs = 1; cs <= n; cs++) {
        char a, b; int c;
        cin >> a >> b >> c;
        vector<vector<int>> m(c, vector<int>(c));
        for (int i = 0; i < c; i++)
            for (int j = 0; j < c; j++) cin >> m[i][j];
        bool issym = true;
        for (int i = 0; i < c; i++)
            for (int j = 0; j < c; j++)
                if (m[i][j] != m[c - 1 - i][c - 1 - j]) issym = false;
        cout << "Test #" << cs << ": " << (issym ? "Symmetric.\n" : "Non-symmetric.\n");
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿受限於 `int` 無法安全容納 $[-2^{32}, 2^{32}]$ 的數值，且未檢查 `m[i][j] < 0` ，遇到包含負數的對稱矩陣時會錯誤輸出 `Symmetric.` ；改為 `long long` 並在讀入時同步檢查非負性後首次提交即通過評測。

### Correct Code (First Submission Accepted)
```cpp
#include <iostream>
#include <vector>
using namespace std;
int main()
{
    int n;
    if (!(cin >> n))return 0;
    for (int cs = 1; cs <= n; cs++) {
        char a, b;
        int c;
        cin >> a >> b >> c;
        vector<vector<long long>>m(c,vector<long long>(c));
        bool issym = true;
        for (int i = 0; i < c; i++) {
            for (int j = 0; j < c; j++) {
                cin >> m[i][j];
                if (m[i][j] < 0) {
                    issym = false;
                }
            }
        }
        for (int i = 0; i < c&&issym; i++) {
            for (int j = 0; j < c; j++) {
                if (m[i][j] != m[c - 1 - i][c - 1 - j]) {
                    issym = false;
                    break;
                }
            }
        }
        if (issym) {
            cout << "Test #" << cs << ": Symmetric.\n";
        }
        else {
            cout << "Test #" << cs << ": Non-symmetric.\n";
        }
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 透過 `vector<vector<long long>>` 完整容納 64 位元整數範圍，並在讀入階段檢查非負性同時確保所有輸入值皆被消耗完畢；隨後以中心點對稱條件 `m[i][j] != m[c - 1 - i][c - 1 - j]` 搭配 `&& issym` 提早剪枝，首次提交即通過 UVa 官方評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `2` / `N = 3` (`5 1 3 / 2 0 2 / 3 1 5`) / `N = 3` (`5 1 3 / 2 0 2 / 0 1 5`) | `Test #1: Symmetric.` / `Test #2: Non-symmetric.` | `Test #1: Symmetric.` / `Test #2: Non-symmetric.` | 驗證官方範例的中心對稱判斷與輸出格式 |
| **Boundary case** | `2` / `N = 1` (`0`) / `N = 1` (`-1`) | `Test #1: Symmetric.` / `Test #2: Non-symmetric.` | `Test #1: Symmetric.` / `Test #2: Non-symmetric.` | 測試 $1 \times 1$ 最小矩陣的非負與負數邊界 |
| **Edge case** | `2` / `N = 2` (`-1 2 / 2 -1`) / `N = 2` (`4294967296 0 / 0 4294967296`) | `Test #1: Non-symmetric.` / `Test #2: Symmetric.` | `Test #1: Non-symmetric.` / `Test #2: Symmetric.` | 驗證含負數的中心對稱矩陣及 $2^{32}$ 邊界大數不溢位 |
| **Stress case** | 多組接近 $n = 100$ 上限之矩陣測資 | 皆在時間限制內精確輸出結果 | Accepted | 驗證 $O(c^2)$ 掃描與提早剪枝的執行效能 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交至 UVa Online Judge 即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | 僅檢查中心對稱，遺漏非負檢查 | 讀入時同步檢查 `m[i][j] < 0` 並驗證中心對稱 |
| **Edge Cases** | `int` 在 $\pm 2^{32}$ 溢位、負數矩陣誤判 | 使用 `long long` 完整涵蓋 $\pm 2^{32}$ 與負數邊界 |
| **Output Handling** | 負數或溢位測資輸出錯誤 | 嚴格輸出 `Test #cs: Symmetric.` / `Non-symmetric.` |
| **Complexity** | $O(\sum c^2)$ （不完整） | $O(\sum c^2)$ 時間、 $O(c^2)$ 空間 |
| **Code Quality** | 缺少型別防溢位與剪枝 | 巢狀 `vector<long long>` 清晰安全、提早 `break` 一次過關 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 在閱讀題意時第一時間注意到底下三個重點：「元素可達 $\pm 2^{32}$ （必須用 `long long` ）」、「所有元素必須非負」、「對稱是指中心點對稱 `m[c - 1 - i][c - 1 - j]` 」，並在讀入階段即使發現負數也依然把整組矩陣讀完才結束判斷，確保後續測資的輸入流完全對齊。
- **學到的教訓（Lesson learned）：** 在多組測資題目中，發現條件不合法時**絕不能中途 `break` 跳出輸入迴圈**，必須先把該組剩餘數字讀完、再用旗標控制是否跳過後續檢查。
- **下一步行動（Next action）：** 未來解二維矩陣對稱或大數網格題時，延續 `vector<vector<long long>>` + 讀入階段同步檢查非負 + 中心對稱索引 `m[c - 1 - i][c - 1 - j]` 的標準做法。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 11349 - Symmetric Matrix | Gemini | 協助將一次 AC 的 `long long` 中心對稱判斷、非負邊界與複雜度分析整理成標準報告格式 | 親自獨立撰寫 C++ 程式碼並於首次提交即通過 UVa Online Judge Accepted 評測 |

---
