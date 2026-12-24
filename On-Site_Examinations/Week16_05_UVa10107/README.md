# Code Review Report: UVa 10107 - What is the Median?

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 10107
- **Problem Title:** What is the Median?
- **Problem Link:** https://onlinejudge.org/external/101/10107.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (Initial submission: Wrong Answer due to 32-bit `int` overflow in `s[n / 2 - 1] + s[n / 2]`)
- **Source Code (Initial/Fail):** [src/UVa10107_fail.cpp](src/UVa10107_fail.cpp)
- **Source Code (Final/Accepted):** [src/UVa10107.cpp](src/UVa10107.cpp)
- **Review Date:** 2026-12-22

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 一連串非負整數 $X$ （每行一個整數，總數量少於 $10,000$ 個），持續讀取直到檔案結尾（EOF）。每個整數 $X$ 的數值滿足 $0 \le X < 2^{31}$ 。
- **預期輸出是什麼？（What is the expected output?）**
  - 每讀入一個新的整數後，立刻計算並輸出「目前為止已讀入的所有整數」的**動態中位數（Running Median）**：
    - 若當前總個數 $n$ 為奇數：輸出排序後正中央的元素 $s[\lfloor n / 2 \rfloor]$ 。
    - 若當前總個數 $n$ 為偶數：輸出排序後中間兩個元素的平均值並**無條件捨去小數部分**（即 $\lfloor \frac{s[n / 2 - 1] + s[n / 2]}{2} \rfloor$ ）。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 每次讀入一個新數字就必須輸出一次當前中位數，且必須維持數列處於排序狀態。
  - **關鍵溢位陷阱：** 雖然每個輸入元素 $X < 2^{31}$ 可以放入 32 位元有號整數 `int` ，但在偶數長度計算兩個中位數相加 `s[n / 2 - 1] + s[n / 2]` 時，總和最高可達 $2^{32} - 2$ ，會超出 `int` 上限（ $2^{31} - 1 = 2,147,483,647$ ）導致溢位。
- **核心解決任務？（What is the core task you must solve?）**
  - 持續讀取整數直到 EOF，使用有序插入維持序列遞增，並以 64 位元整數 `long long` 安全計算並輸出奇數或偶數長度的動態中位數。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 因為每讀入一個新數字就要立刻取中位數，若每次都呼叫 `std::sort` 重新排序會產生不必要的開銷；利用序列「原本就已經排序好」的性質，可以直接呼叫二分搜尋 `lower_bound(s.begin(), s.end(), x)` 在 $O(\log n)$ 時間找到插入位置，再以 `s.insert(it, x)` 插入維持遞增順序，最後直接用 `O(1)` 索引取出中位數。
- **一開始注意到的困難、風險或模糊之處？**
  - 演算法邏輯本身完全正確，但首次提交卻收到 **Wrong Answer**。逐行檢查後立刻發現是資料型別溢位：雖然題目保證每個 $X < 2^{31}$ ，但偶數個數時 `(s[n / 2 - 1] + s[n / 2]) / 2` 會先執行加法，若兩個數都接近 $2^{31} - 1$ ，相加結果會溢位成負數。
- **為什麼最初的提交會失敗？**
  - 僅使用 `int` 儲存元素並直接進行加法運算，當 `s[n / 2 - 1] + s[n / 2] > 2147483647` 時發生有號整數溢位（Undefined Behavior），導致中位數計算錯誤。

### Final Strategy
- **最終採用什麼方法？**
  - 將讀取變數 `x` 與動態陣列 `vector<long long> s` 全面升級為 64 位元整數 `long long` ；在 `while (cin >> x)` 迴圈內，使用 `auto it = lower_bound(s.begin(), s.end(), x);` 與 `s.insert(it, x);` 維持序列遞增有序；接著依 `n = s.size()` 的奇偶性輸出 `s[n / 2]` 或 `(s[n / 2 - 1] + s[n / 2]) / 2` 。
- **為什麼這個方法有效？**
  - `lower_bound` 搭配 `s.insert` 嚴格維持迴圈不變量「陣列 `s` 隨時處於非遞減排序狀態」；升級為 `long long` 後，兩中位數相加最大值 $2 \times (2^{31} - 1) = 4,294,967,294$ 遠小於 `long long` 上限（約 $9.22 \times 10^{18}$ ），徹底杜絕溢位，因此第二次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 僅有 1 個元素（ $n = 1$ ，奇數直接輸出 `s[0]` ）、2 個元素皆接近 `INT_MAX` （如 `2000000000` 與 `2000000000` ）、包含 `0` 與重複數值，以及偶數個數平均時需要整數截斷（如 `(1 + 4) / 2 = 2` ）。

### Complexity Analysis
- **Time Complexity:** 每次插入執行 `lower_bound` 為 $O(\log n)$ 、 `vector::insert` 搬移元素為 $O(n)$ ，總計 $N$ 筆輸入為 $O(N^2)$ （ $N < 10,000$ ）。
- **Space Complexity:** $O(N)$ ，使用 `vector<long long> s` 儲存所有已讀入的整數。
- **Explanation:** 在 $N < 10,000$ 的規模下，連續記憶體搬移的常數極小（實際執行時間遠低於時限），遠比每次重新呼叫 `std::sort` （ $O(N^2 \log N)$ ）更快。

---

## 4. Pseudocode
```text
START
1. 宣告 long long x 與動態陣列 vector<long long> s
2. WHILE 成功讀取整數 x (直到 EOF):
3.     使用 lower_bound 在已排序陣列 s 中尋找第一個 >= x 的位置 it
4.     將 x 插入位置 it
5.     n = s.size()
6.     IF n % 2 != 0 THEN
7.         輸出 s[n / 2] 並換行
8.     ELSE
9.         輸出 (s[n / 2 - 1] + s[n / 2]) / 2 並換行
10.    END IF
11. END WHILE
END
```

---

## 5. Fail Code vs Correct Code

### Fail Code (Wrong Answer due to `int` Overflow on Median Sum)
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    int x;
    vector<int>s;
    while (cin >> x) {
        auto it = lower_bound(s.begin(), s.end(), x);
        s.insert(it, x);
        
        size_t n= s.size();
        if (n % 2 != 0) {
            cout << s[n / 2] << "\n";
        }
        else {
            cout << (s[n / 2 - 1] + s[n / 2]) / 2 << "\n";
        }
    }
    return 0;
}
```

**Why it failed:**
- **直接技術原因：** 使用 32 位元 `int` 儲存輸入元素，在偶數長度計算 `(s[n / 2 - 1] + s[n / 2]) / 2` 時，分子加法超過 `INT_MAX` （ `2,147,483,647` ）而發生有號整數溢位。
- **會導致錯誤的測資情境：** 例如依序輸入 `2000000000` 與 `2000000000` ，相加後為 `4,000,000,000` 超出 `int` 上限溢位成負數 `-294967296` ，除以 `2` 後錯誤輸出 `-147483648` （正解應為 `2000000000` ）。

### Correct Code (Accepted)
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    long long x;
    vector<long long>s;
    while (cin >> x) {
        auto it = lower_bound(s.begin(), s.end(), x);
        s.insert(it, x);
        
        size_t n= s.size();
        if (n % 2 != 0) {
            cout << s[n / 2] << "\n";
        }
        else {
            cout << (s[n / 2 - 1] + s[n / 2]) / 2 << "\n";
        }
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 將元素型別改為 64 位元 `long long` 後，`s[n / 2 - 1] + s[n / 2]` 在所有合法輸入下皆不會溢位；搭配 `lower_bound` 與 `insert` 維持序列有序，第二次提交即通過 UVa 官方評測獲得 Accepted。
- **如何解決原本失敗的情境：** 輸入兩筆 `2000000000` 時，相加結果 `4000000000LL` 完整保留於 `long long` 中，除以 `2` 後精確輸出 `2000000000` 。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `1` / `3` / `4` / `60` / `70` / `50` / `2` | `1` / `2` / `3` / `3` / `4` / `27` / `4` | `1` / `2` / `3` / `3` / `4` / `27` / `4` | 驗證官方範例的動態插入排序與奇偶數中位數截斷 |
| **Boundary case** | `0` / `0` | `0` / `0` | `0` / `0` | 測試最小值 `0` 與重複元素插入 |
| **Edge case** | `2000000000` / `2000000000` | `2000000000` / `2000000000` | `2000000000` / `2000000000` | 專門驗證原失敗版 `int` 加法溢位的極端大數情境 |
| **Stress case** | 接近 $10,000$ 筆大數輸入之完整測資檔 | 全數在時間限制內精確輸出 | Accepted | 驗證 `lower_bound` + `vector::insert` 在滿載規模下的效能 |

- **關於先前失敗測資的修正說明：** 首次提交因使用 `int` 導致兩個接近 $2^{31}$ 的中位數相加時發生溢位而取得 Wrong Answer；全面改用 `long long` 後，所有大數邊界測資皆正確通過並獲得 Accepted。

---

## 7. Difference and Reflection

### Key Differences
| Item | Fail Code | Correct Code |
| :--- | :--- | :--- |
| **Logic** | `int` 型別執行 `s[n / 2 - 1] + s[n / 2]` | `long long` 型別執行 `s[n / 2 - 1] + s[n / 2]` |
| **Edge Cases** | 兩中位數相加超過 $2^{31} - 1$ 時溢位成負數 | 完整涵蓋 $0 \le X < 2^{31}$ 兩數相加不溢位 |
| **Output Handling** | 極端偶數測資輸出錯誤負值 | 精確輸出無溢位之中位數 |
| **Complexity** | $O(N^2)$ 時間（含溢位錯誤） | $O(N^2)$ 時間、 $O(N)$ 空間 |
| **Code Quality** | 忽略中間運算式溢位風險 | 有序插入效率佳、型別安全、成功 AC |

### Reflection
- **根本原因（Root cause）：** 讀題時看到 $X < 2^{31}$ 就直覺認為 `int` 足夠儲存，卻忽略了**中間運算式** `s[n / 2 - 1] + s[n / 2]` 會把兩個最大值相加而達到 $2^{32} - 2$ ，直接突破 `int` 上限。
- **學到的教訓（Lesson learned）：**
  1. 決定變數型別時，不能只看「單一輸入值範圍」，必須評估**整個運算過程中可能出現的最大中間值**（例如兩數相加或相乘）。
  2. 針對平均數 `(a + b) / 2` ，除了直接改用 `long long` 之外，也可以寫成 `a + (b - a) / 2` （當 $b \ge a \ge 0$ ）從算式上徹底避免加法溢位。
- **下一步行動（Next action）：** 未來解動態統計、大數平均或數值上限接近 $2^{31}$ 的題目時，一律優先使用 `long long` 儲存與運算。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 10107 - What is the Median? | Gemini | 協助確認 `int` 中間運算溢位導致 WA 的原因，並將 Fail/AC 對照整理成標準報告格式 | 親自撰寫原始 C++ 程式碼、升級 `long long` 並於第二次提交通過 UVa Accepted 評測 |

---
