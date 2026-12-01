# Code Review Report: UVa 10057 - A mid-summer night's dream.

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 10057
- **Problem Title:** A mid-summer night's dream.
- **Problem Link:** https://onlinejudge.org/external/100/10057.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期僅考慮奇數長度單一中位數的未完成草稿與最終同時涵蓋奇偶數中位數區間的 AC 版本）
- **Source Code (Final/Accepted):** [src/UVa10057.cpp](src/UVa10057.cpp)
- **Review Date:** 2026-11-24

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 多組測試資料，持續讀取直到檔案結尾（EOF）。每組測資的第一行為一個正整數 $n$ （ $0 < n \le 1,000,000$ ），代表數列的元素個數；接下來的 $n$ 行（或以空白分隔）包含 $n$ 個整數 $X_1, X_2, \dots, X_n$ （ $0 \le X_i < 65536$ ）。
- **預期輸出是什麼？（What is the expected output?）**
  - 針對每一組測資，找出一或多個整數 $A$ ，使得所有元素與 $A$ 的絕對差值總和

$$\sum_{i=1}^{n} \vert{}X_i - A\vert{}$$

  - 達到最小值，並在同一行依序輸出三個以單一空格分隔的整數：
    1. 所有能使距離總和最小的整數 $A$ 中，**最小的那一個數值**。
    2. 輸入數列 $X_1, \dots, X_n$ 中，**滿足使距離總和最小條件的元素個數**。
    3. 總共有多少個**不同的整數 $A$**（不限於出現在輸入數列中）能使距離總和達到該最小值。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 元素數量上限高達 $n \le 1,000,000$ ，必須使用 $O(n \log n)$ 的排序演算法（如 `std::sort` ），不可使用 $O(n^2)$ 排序或暴力枚舉所有候選值 $A$ 。
  - 當 $n$ 為**偶數**時，排序後正中央有兩個元素 $s[\frac{n}{2} - 1]$ 與 $s[\frac{n}{2}]$ ，任何落在閉區間 $[s[\frac{n}{2} - 1], s[\frac{n}{2}]]$ 內的整數 $A$ 都能使距離總和達到相同的最小值，因此第三個輸出值為 $s[\frac{n}{2}] - s[\frac{n}{2} - 1] + 1$ 。
- **核心解決任務？（What is the core task you must solve?）**
  - 將數列由小到大排序，找出中位數上下界 `min_mid` 與 `max_mid` ，統計輸入中落在 `[min_mid, max_mid]` 的元素數量與該閉區間內的整數總數並輸出。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 根據一維數線絕對值距離總和最小化的性質（ $L_1$ 範數最佳化）：將數列由小到大排序為 $s[0] \le s[1] \le \dots \le s[n - 1]$ 後，若 $n$ 為奇數，唯一最佳解為正中央元素 $s[\frac{n - 1}{2}]$ ；若 $n$ 為偶數，則閉區間 $[s[\frac{n}{2} - 1], s[\frac{n}{2}]]$ 內的**每一個整數**都能讓左右兩側相抵消，使距離總和達到相同的最小值。
- **一開始注意到的困難、風險或模糊之處？**
  - 如果分開寫 `if (n % 2 == 1)` 與 `else` 兩套邏輯容易重複且出錯；仔細觀察整數除法性質後發現，**無論 $n$ 是奇數還是偶數，中位數區間的下界都統一為 `s[(n - 1) / 2]` ，上界都統一為 `s[n / 2]` **（當 $n$ 為奇數時 `(n - 1) / 2 == n / 2` ，上下界自動重合為同一個值），可以直接用同一套公式算出三個答案。
- **為什麼最初的草稿尚未完整？**
  - 僅針對奇數長度取單一中位數 `s[n / 2]` 並計算 `s[i] == mid` 的草稿在 $n$ 為偶數（例如 `1 2` ）時，會錯誤輸出 `2 1 1` （正確應為 `1 2 2` ）。

### Final Strategy
- **最終採用什麼方法？**
  - 使用 `while (cin >> n)` 讀取每組測資直到 EOF；讀入 `vector<int> s(n)` 後呼叫 `sort(s.begin(), s.end());` 排序，接著計算：
    - `int min_mid = s[(n - 1) / 2];` （最佳解最小整數）
    - `int max_mid = s[n / 2];` （最佳解最大整數）
    - 單趟掃描 `s` ，統計所有滿足 `s[i] >= min_mid && s[i] <= max_mid` 的元素個數 `count` 。
    - 計算該閉區間內的相異整數總數 `int total = max_mid - min_mid + 1;` 。
    - 輸出 `min_mid << " " << count << " " << total << "\n"` 。
- **為什麼這個方法有效？**
  - 統一公式 `min_mid = s[(n - 1) / 2]` 與 `max_mid = s[n / 2]` 無縫兼顧了奇數長度（ `min_mid == max_mid` ，此時 `total = 1` ）與偶數長度（ `min_mid <= max_mid` ，包含兩中位數相等與相異兩種子情形）；在 $n \le 10^6$ 的規模下，`std::sort` 為 $O(n \log n)$ 時間，後續統計僅需一次 $O(n)$ 線性掃描，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 單一元素數列（ $n = 1$ ，輸出 `s[0] 1 1` ）、偶數長度且兩中位數相等（如 `2 2` ，輸出 `2 2 1` ）、偶數長度且兩中位數相異（如 `1 4` ，輸出 `1 2 4` ，因為 $A \in \{1, 2, 3, 4\}$ 皆使距離和為 $3$ ）、數列中存在與中位數相同的重複元素（如 `1 2 2 3` ，輸出 `2 2 1` ），以及 $n = 1,000,000$ 大規模測資。

### Complexity Analysis
- **Time Complexity:** 每組測資 $O(n \log n)$ ，總計 $T$ 組測資為 $O(T \cdot n \log n)$ 。
- **Space Complexity:** $O(n)$ ，使用長度為 $n$ 的 `vector<int> s` 儲存單組數列。
- **Explanation:** 排序階段佔主導時間 $O(n \log n)$ ，統計區間內元素個數僅需單趟 $O(n)$ 掃描；在 $n \le 1,000,000$ 限制下執行速度極快，且計數變數 `count` 與 `total` 皆在 `int` 安全範圍內。

---

## 4. Pseudocode
```text
START
1. WHILE 成功讀取元素個數 n (直到 EOF):
2.     宣告長度為 n 的整數陣列 s 並依序讀入 n 個整數
3.     將陣列 s 由小到大排序
4.     min_mid = s[(n - 1) / 2]
5.     max_mid = s[n / 2]
6.     初始化 count = 0
7.     FOR i = 0 TO n - 1:
8.         IF s[i] >= min_mid AND s[i] <= max_mid THEN
9.             count = count + 1
10.        END IF
11.    END FOR
12.    total = max_mid - min_mid + 1
13.    輸出 min_mid + " " + count + " " + total 並換行
14. END WHILE
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期僅考慮單一中位數的未完成草稿)
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 撰寫過程中的未完成草稿：僅取單一中位數 s[n / 2]，未考慮偶數長度下 [s[(n-1)/2], s[n/2]] 區間內所有整數皆為最佳解
int main() {
    int n;
    while (cin >> n) {
        vector<int> s(n);
        for (int i = 0; i < n; i++) cin >> s[i];
        sort(s.begin(), s.end());
        int mid = s[n / 2];
        int count = 0;
        for (int x : s) if (x == mid) count++;
        cout << mid << " " << count << " " << 1 << "\n";
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿在 $n$ 為偶數（如輸入 `2` / `10` / `20` ）時，會誤把較大的 `20` 當作最小最佳解、只計算 `20` 的出現次數 `1` ，並誤以為最佳整數 $A$ 只有 `1` 個（實際上有 `10` 到 `20` 共 `11` 個）；改用 `min_mid = s[(n - 1) / 2]` 與 `max_mid = s[n / 2]` 界定最佳閉區間後首次提交即通過評測。

### Correct Code (First Submission Accepted)
```cpp
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;
int main()
{
    int n;
    while (cin >> n) {
        vector<int>s(n);
        for (int i = 0; i < n; i++) {
            cin>>s[i];
        }
        sort(s.begin(), s.end());
        int min_mid = s[(n - 1) / 2];
        int max_mid = s[n / 2];
        int count = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] >= min_mid && s[i] <= max_mid) {
                count++;
            }
        }
        int total = max_mid - min_mid + 1;
        cout << min_mid << " " << count << " " << total << "\n";
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 排序後，任何整數 $A \in [s[(n - 1) / 2], s[n / 2]]$ 皆使 $\sum \vert{}X_i - A\vert{}$ 達到全域最小值；此閉區間上下界統一了奇數與偶數長度的中位數性質，透過線性掃描統計區間內輸入元素個數 `count` 與區間整數寬度 `max_mid - min_mid + 1` ，首次提交即通過 UVa 官方評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `2` / `10` / `10` / `4` / `1` / `2` / `2` / `3` | `10 2 1` / `2 2 1` | `10 2 1` / `2 2 1` | 驗證官方範例偶數長度（兩中位數相等時）的三項輸出 |
| **Boundary case** | `1` / `42` / `2` / `0` / `65535` | `42 1 1` / `0 2 65536` | `42 1 1` / `0 2 65536` | 測試最小長度 $n = 1$ 與元素上下界 `0` 、 `65535` 構成的最大整數區間寬度 |
| **Edge case** | `4` / `1` / `3` / `5` / `7` / `3` / `5` / `5` / `5` | `3 2 3` / `5 3 1` | `3 2 3` / `5 3 1` | 測試偶數長度兩中位數相異（ `3, 4, 5` 共 3 個最佳整數）與奇數全相同元素 |
| **Stress case** | 包含 $n = 1,000,000$ 筆隨機整數之滿載測資 | 皆在時間限制內精確輸出結果 | Accepted | 驗證 $n = 10^6$ 上限下 `std::sort` 與線性統計的執行效能 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交至 UVa Online Judge 即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | 僅取單一索引 `s[n / 2]` 並比對 `x == mid` | 統一使用 `min_mid = s[(n - 1) / 2]` 與 `max_mid = s[n / 2]` 定義閉區間 |
| **Edge Cases** | 偶數長度且兩中位數不同時會算錯最小值、個數與候選總數 | 完整涵蓋奇偶數長度、重複中位數與 $n = 1$ 邊界 |
| **Output Handling** | 偶數測資三個輸出值皆有誤差 | 精確輸出 `min_mid count total` |
| **Complexity** | $O(n \log n)$ （未完成） | $O(T \cdot n \log n)$ 時間、 $O(n)$ 空間 |
| **Code Quality** | 需額外分奇偶特判 | 單一閉區間公式統一奇偶情況、邏輯簡潔、一次通過評測 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 在推導絕對值距離和最小化時，利用「排序後閉區間 $[s[(n - 1) / 2], s[n / 2]]$ 」將奇數長度（退化為單點）與偶數長度（延伸為整數區間）完美統一成同一組公式，不需要寫任何 `if (n % 2 == 0)` 分支判斷，大幅降低了條件漏寫的風險。
- **學到的教訓（Lesson learned）：** 遇到一維數線距離總和（Manhattan distance / $L_1$ 距離）最小化問題時，永遠先想到「排序取中位數（偶數項則取兩中位數之間的閉區間）」；而 `[(n - 1) / 2, n / 2]` 是 0-indexed 陣列中同時處理奇數與偶數中位數的萬用索引公式。
- **下一步行動（Next action）：** 未來解中位數區間、距離總和最小化或大數據排序統計題時，直接套用 `sort` + `s[(n - 1) / 2]` 與 `s[n / 2]` 的閉區間計算模板。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 10057 - A mid-summer night's dream. | Gemini | 協助將一次 AC 的 $L_1$ 距離最小化與奇偶中位數閉區間推導、複雜度分析整理成標準報告格式 | 親自獨立撰寫 C++ 程式碼並於首次提交即通過 UVa Online Judge Accepted 評測 |

---
