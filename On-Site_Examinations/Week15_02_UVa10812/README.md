# Code Review Report: UVa 10812 - Beat the Spread!

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 10812
- **Problem Title:** Beat the Spread!
- **Problem Link:** https://onlinejudge.org/external/108/10812.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (Initial submission: Wrong Answer due to checking `((s + d) / 2) % 2 != 0` instead of `(s + d) % 2 != 0`)
- **Source Code (Initial/Fail):** [src/UVa10812_fail.cpp](src/UVa10812_fail.cpp)
- **Source Code (Final/Accepted):** [src/UVa10812.cpp](src/UVa10812.cpp)
- **Review Date:** 2026-12-15

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 第一行包含一個正整數 $n$ ，代表測試資料的組數。接下來的 $n$ 行中，每一行包含兩個非負整數 $s$ 與 $d$ ，分別代表兩隊最終得分的**總和（Sum）**以及**差的絕對值（Absolute Difference）**。
- **預期輸出是什麼？（What is the expected output?）**
  - 針對每一組測資，反推出兩隊的最終得分 $a$ 與 $b$ （必須為非負整數，且滿足 $a \ge b$ ），並以較大者在前、較小者在後的格式輸出 `a b` 。
  - 如果不存在合法的非負整數解，則輸出一行 `impossible` （全小寫）。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 設兩隊得分為 $a, b$ 且 $a \ge b \ge 0$ ，則聯立方程組為 $a + b = s$ 與 $a - b = d$ ，解得 $a = \frac{s + d}{2}$ 、 $b = \frac{s - d}{2}$ 。
  - 合法解必須同時滿足兩個充要條件：
    1. **非負性：** $s \ge d$ （確保 $b = \frac{s - d}{2} \ge 0$ ）。
    2. **整數性：** $s + d$ 必須為**偶數**（確保 $\frac{s + d}{2}$ 與 $\frac{s - d}{2}$ 皆能整除為整數）。
  - 考量測資數值可能較大，使用 `long long` 讀取並運算 `s + d` 以防止整數溢位。
- **核心解決任務？（What is the core task you must solve?）**
  - 讀取 $n$ 組 $(s, d)$ ，檢查是否同時滿足 `s >= d` 與 `(s + d) % 2 == 0` ；若成立則輸出較大得分與較小得分，否則輸出 `impossible` 。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 透過二元一次聯立方程式直接求解 $a = \frac{s + d}{2}$ 與 $b = \frac{s - d}{2}$ ，並排除不合法的情形（ $s < d$ 會出現負分，或無法被 $2$ 整除會出現小數分數），輸出時直接先印 `a` 再印 `b` （因 $d \ge 0$ 保證 $a \ge b$ ）。
- **一開始注意到的困難、風險或模糊之處？**
  - 首次提交收到 **Wrong Answer**，經檢視條件判斷式後立刻抓出錯誤：原本寫成 `((s + d) / 2) % 2 != 0` ，這實際上是在檢查「**商數 $a$ 本身是否為奇數**」，而不是檢查「 **$s + d$ 是否能被 $2$ 整除**」。一旦正確解答的得分 $a$ 是奇數（例如 `s = 10, d = 4` $\rightarrow$ `a = 7, b = 3` ），就會被誤判為 `impossible` ；而且當 `s + d` 為奇數時（如 `s = 5, d = 2` ）， `(5 + 2) / 2 = 3` 反而誤觸或漏判真正的奇偶條件。
- **為什麼最初的提交會失敗？**
  - 多寫了一層 `/ 2` 導致判斷對象從「 `s + d` 的奇偶性」變成「得分 `a` 的奇偶性」，直接破壞整數解的判定條件。

### Final Strategy
- **最終採用什麼方法？**
  - 讀取組數 `n` 後，在 `while (n--)` 迴圈內以 `long long s, d;` 讀入總和與差值，將判斷條件修正為 `if (s < d || (s + d) % 2 != 0)` 輸出 `"impossible\n"` ；否則計算 `a = (s + d) / 2` 與 `b = (s - d) / 2` 並輸出 `a << " " << b << "\n"` 。
- **為什麼這個方法有效？**
  - 當 `s >= d` 且 `(s + d) % 2 == 0` 同時成立時， $s + d$ 為偶數且 $s - d = (s + d) - 2d$ 必然也是偶數且 $\ge 0$ ，因此 $a$ 與 $b$ 必定為合法的非負整數且滿足 $a \ge b$ ；使用 `long long` 同時防範大數相加溢位，因此修正後即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 總和與差皆為零（ `0 0` $\rightarrow$ `0 0` ）、差為零（ `10 0` $\rightarrow$ `5 5` ，得分皆為奇數但為合法解）、總和小於差（ `20 40` $\rightarrow$ `impossible` ）、 `s >= d` 但 `s + d` 為奇數（ `5 2` $\rightarrow$ `impossible` ），以及兩隊得分皆為奇數的合法解（ `10 4` $\rightarrow$ `7 3` ）。

### Complexity Analysis
- **Time Complexity:** 每組測資 $O(1)$ ，總計 $n$ 組測資為 $O(n)$ 。
- **Space Complexity:** $O(1)$ ，僅使用常數個 `long long` 與 `int` 變數。
- **Explanation:** 每筆測資僅執行固定次數的算術與餘數運算，時間與空間皆為最優常數級別。

---

## 4. Pseudocode
```text
START
1. 讀取測資組數 n
2. WHILE n > 0 (每次執行後 n 減 1):
3.     讀取兩個非負整數 s, d (使用 long long)
4.     IF s < d OR (s + d) % 2 != 0 THEN
5.         輸出 "impossible" 並換行
6.     ELSE
7.         a = (s + d) / 2
8.         b = (s - d) / 2
9.         輸出 a + " " + b 並換行
10.    END IF
11. END WHILE
END
```

---

## 5. Fail Code vs Correct Code

### Fail Code (Wrong Answer due to Checking `((s + d) / 2) % 2 != 0`)
```cpp
#include <iostream>
using namespace std;
int main()
{
    int n;
    cin >> n;
    while (n--) {
        long long s, d;
        cin >> s >> d;
        if (s < d || ((s + d) / 2) % 2 != 0) {
            cout << "impossible\n";
        }
        else {
            long long a = (s + d) / 2;
            long long b = (s - d) / 2;
            cout << a << " " << b << "\n";
        }
    }
    return 0;
}
```

**Why it failed:**
- **直接技術原因：** 第 10 行誤將整數條件寫成 `((s + d) / 2) % 2 != 0` ，變成檢查得分 `a` 是否為偶數，而非檢查 `s + d` 是否能被 `2` 整除。
- **會導致錯誤的測資情境：** 例如輸入 `10 4` （正解為 `7 3` ），因 `(10 + 4) / 2 = 7` 為奇數而誤輸出 `impossible` ；相反地，若輸入 `5 2` （正解為 `impossible` ），因 `(5 + 2) / 2 = 3` （整數截斷後）亦錯判，而輸入 `4 1` 時 `(4 + 1) / 2 = 2` 則會被誤判為合法解並輸出 `2 1` 。

### Correct Code (Accepted)
```cpp
#include <iostream>
using namespace std;
int main()
{
    int n;
    cin >> n;
    while (n--) {
        long long s, d;
        cin >> s >> d;
        if (s < d || (s + d) % 2 != 0) {
            cout << "impossible\n";
        }
        else {
            long long a = (s + d) / 2;
            long long b = (s - d) / 2;
            cout << a << " " << b << "\n";
        }
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 將條件修正為 `s < d || (s + d) % 2 != 0` 直接驗證 $\frac{s + d}{2}$ 與 $\frac{s - d}{2}$ 為非負整數的充要條件，搭配 `long long` 預防 `s + d` 溢位，第二次提交即通過 UVa 官方評測獲得 Accepted。
- **如何解決原本失敗的情境：** 輸入 `10 4` 時 `(10 + 4) % 2 == 0` 成立，正確輸出 `7 3` ；輸入 `4 1` 時 `(4 + 1) % 2 == 1 != 0` 成立，正確輸出 `impossible` 。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `2` / `40 20` / `20 40` | `30 10` / `impossible` | `30 10` / `impossible` | 驗證官方範例的基本聯立方程式求解與 `s < d` 過濾 |
| **Boundary case** | `2` / `0 0` / `10 0` | `0 0` / `5 5` | `0 0` / `5 5` | 測試零分邊界與兩隊同分（得分皆為奇數 `5` ）的合法解 |
| **Edge case** | `3` / `10 4` / `4 1` / `5 2` | `7 3` / `impossible` / `impossible` | `7 3` / `impossible` / `impossible` | 專門驗證原失敗版誤判的奇數合法得分與不可整除測資 |
| **Stress case** | UVa 官方多組大數測資（使用 `long long` ） | 全部結果精確無溢位 | Accepted | 驗證 `long long` 與 `(s + d) % 2 != 0` 在官方測資下的正確性 |

- **關於先前失敗測資的修正說明：** 首次提交因誤寫 `((s + d) / 2) % 2 != 0` 導致奇數合法得分（如 `10 4` ）與不可整除測資（如 `4 1` ）皆被誤判而取得 Wrong Answer；移除多餘的 `/ 2` 改為 `(s + d) % 2 != 0` 後，所有測資皆正確通過並獲得 Accepted。

---

## 7. Difference and Reflection

### Key Differences
| Item | Fail Code | Correct Code |
| :--- | :--- | :--- |
| **Logic** | 檢查 `((s + d) / 2) % 2 != 0` （誤檢商數奇偶性） | 檢查 `(s + d) % 2 != 0` （驗證是否能被 `2` 整除） |
| **Edge Cases** | 奇數合法得分誤判 `impossible` 、部分奇數和誤判合法 | 完整涵蓋所有奇偶得分組合、`0 0` 、 `s < d` 與奇數和 |
| **Output Handling** | `10 4` 、 `4 1` 等測資輸出錯誤 | 嚴格輸出正確的 `a b` 或 `impossible` |
| **Complexity** | $O(n)$ （條件判斷錯誤） | $O(n)$ 時間、 $O(1)$ 空間 |
| **Code Quality** | 多餘的 `/ 2` 造成語意偏差 | 條件簡潔精準、使用 `long long` 防溢位、成功 AC |

### Reflection
- **根本原因（Root cause）：** 在寫「判斷 $\frac{s + d}{2}$ 是否為整數」的條件時，不自覺把整個分式 `((s + d) / 2)` 都寫進了 `% 2` 的括號裡，導致語意變成「判斷 $\frac{s + d}{2}$ 是否為偶數」，忽略了整數除法只要 `s + d` 本身對 `2` 取餘數即可判定整除性。
- **學到的教訓（Lesson learned）：** 判斷「某數 $X$ 除以 $k$ 是否為整數」永遠是寫 `X % k == 0` ，絕不是 `(X / k) % k == 0` ；同時在送出前多測一組「結果為奇數」與「和為奇數」的邊界測資，能立刻抓出這類筆誤。
- **下一步行動（Next action）：** 未來遇到聯立方程式求解或整除性判定題時，維持「使用 `long long` 防溢位、直接對分子做 `% k` 檢查」的習慣。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 10812 - Beat the Spread! | Gemini | 協助分析 `((s + d) / 2) % 2 != 0` 導致 WA 的原因，並將修正後的對照內容整理成標準報告格式 | 親自撰寫原始 C++ 程式碼、修正取餘數條件並於第二次提交通過 UVa Accepted 評測 |

---
