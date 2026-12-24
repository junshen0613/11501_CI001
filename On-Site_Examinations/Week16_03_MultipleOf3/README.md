# Code Review Report: Is it multiple of 3?

## 1. Problem Information
- **Platform:** Online Judge (On-Site Examination Week 16)
- **Problem ID:** Week16_03
- **Problem Title:** Is it multiple of 3?
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期直接使用整數型別讀入可能溢位的未完成草稿與最終字串位數和 AC 版本）
- **Source Code (Final/Accepted):** [src/MultipleOf3.cpp](src/MultipleOf3.cpp)
- **Review Date:** 2026-12-22

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 第一行包含一個正整數 $T$ ，代表測試資料的組數。接下來的 $T$ 行中，每一行包含一個正整數 $N$ （數值可能非常大，以字串形式讀入處理）。
- **預期輸出是什麼？（What is the expected output?）**
  - 針對每一組輸入 $N$ ，依據題目規則判斷（將 $1$ 到 $N$ 依序串接形成之數字 $123\dots N$ 是否為 $3$ 的倍數），輸出全大寫的 `YES` 或 `NO` 。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 根據 3 的倍數判別法，一個整數模 $3$ 的餘數等於其各位數字總和模 $3$ 的餘數：

$$123\dots N \equiv \sum_{k=1}^{N} k = \frac{N(N+1)}{2} \pmod 3$$

  - 討論 $N \bmod 3$ 的三種情況：
    - $N \equiv 0 \pmod 3 \implies \frac{N(N+1)}{2} \equiv 0 \pmod 3$ （輸出 `YES` ）
    - $N \equiv 2 \pmod 3 \implies N + 1 \equiv 0 \pmod 3 \implies \frac{N(N+1)}{2} \equiv 0 \pmod 3$ （輸出 `YES` ）
    - $N \equiv 1 \pmod 3 \implies N(N+1) \equiv 1 \times 2 \equiv 2 \pmod 3$ ，無法被 $3$ 整除（輸出 `NO` ）
  - 因此本題完全等價於判斷 **`N % 3 == 1` 時輸出 `NO` ，其餘情況（餘數 `0` 或 `2` ）輸出 `YES`**。
- **核心解決任務？（What is the core task you must solve?）**
  - 以字串讀入正整數 $N$ ，累加其各位數字總和 `sum` 取得 `sum % 3` （即 $N \bmod 3$ ），若為 `1` 輸出 `NO` ，否則輸出 `YES` 。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 如果真的把 $1$ 到 $N$ 串接成超大字串再去除以 $3$ ，時間與空間都會爆掉；透過等差級數公式與同餘性質推導後，發現只需要知道 $N \bmod 3$ 就能在 $O(1)$ 規則內決定答案：唯有當 $N \equiv 1 \pmod 3$ 時答案為 `NO` ，其餘皆為 `YES` 。
- **一開始注意到的困難、風險或模糊之處？**
  - 若 $N$ 的位數超過 `int` 或 `long long` 範圍，直接用整數讀入會發生溢位；改用 `string s` 讀入並累加 `s[i] - '0'` ，既能避免溢位，也能精確得出 $N \equiv \text{sum} \pmod 3$ 。
- **為什麼最初的草稿尚未完整？**
  - 試圖用整數型別讀入或實際模擬字串串接的草稿，在 $N$ 較大時會面臨溢位或 TLE/MLE 問題。

### Final Strategy
- **最終採用什麼方法？**
  - 使用 `if (!(cin >> n)) return 0;` 讀取測資筆數，在 `while (n--)` 迴圈內以 `string s` 讀入 $N$ ，累加各位數字 `sum += s[i] - '0';` ；接著判斷 `if (sum % 3 == 1)` 輸出 `"NO"` ，否則輸出 `"YES"` 並換行。
- **為什麼這個方法有效？**
  - 因為 $10 \equiv 1 \pmod 3$ ，字串各位數字和 `sum` 與原數 $N$ 對 $3$ 嚴格同餘；結合前述同餘分析，`sum % 3 == 1` 為輸出 `NO` 的唯一條件，完全不需構造串接字串，時間僅為 $O(\vert{}s\vert{})$ ，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 最小輸入 $N = 1$ （ `sum = 1` ， `1 % 3 == 1` 輸出 `NO` ）、 $N = 2$ （ `12` 為 3 的倍數， `2 % 3 == 2` 輸出 `YES` ）、 $N = 3$ （ `123` 為 3 的倍數， `3 % 3 == 0` 輸出 `YES` ），以及超大位數整數 $N$ 。

### Complexity Analysis
- **Time Complexity:** 每組測資 $O(L)$ （ $L$ 為數字 $N$ 的位數），總計 $T$ 組測資為 $O(\sum L)$ 。
- **Space Complexity:** $O(L)$ ，僅使用單一字串變數 `s` 儲存輸入數字。
- **Explanation:** 只需單趟掃描輸入字串累加各位數字即可完成判別，無任何大數串接或除法模擬開銷。

---

## 4. Pseudocode
```text
START
1. 讀取測資組數 n (若失敗則結束)
2. WHILE n > 0 (每次執行後 n 減 1):
3.     讀取數字字串 s
4.     初始化 sum = 0
5.     FOR i = 0 TO s.size() - 1:
6.         sum = sum + (s[i] - '0')
7.     END FOR
8.     IF sum % 3 == 1 THEN
9.         輸出 "NO"
10.    ELSE
11.        輸出 "YES"
12.    END IF
13.    輸出換行符號
14. END WHILE
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期使用 `int` 讀入可能溢位的草稿)
```cpp
#include <iostream>
using namespace std;

// 撰寫過程中的未完成草稿：直接使用 int 讀入 N，若輸入為大數將會發生溢位
int main() {
    int n;
    cin >> n;
    while (n--) {
        int x;
        cin >> x;
        if (x % 3 == 1) cout << "NO\n";
        else cout << "YES\n";
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿受限於 `int` 範圍，無法安全處理超過 $2 \times 10^9$ 的大數測資；改用 `string s` 讀入並累加各位數字總和 `sum` 後，無論位數多大皆可精確計算 `sum % 3` 並於首次提交即通過評測。

### Correct Code (First Submission Accepted)
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

int main()
{
    int n;
    if (!(cin >> n))return 0;
    while (n--) {
        string s;
        cin >> s;
        int sum = 0;
        for (int i = 0; i < s.size(); i++) {
            sum += s[i] - '0';
        }
        if (sum % 3 == 1) {
            cout << "NO";
        }
        else {
            cout << "YES";
        }
        cout << "\n";
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 透過 `string s` 讀入並累加各位數字，利用 $10 \equiv 1 \pmod 3$ 同餘性質取得精確的 $N \bmod 3$ ；再以 `sum % 3 == 1` 判斷輸出 `"NO"` 、其餘輸出 `"YES"` ，首次提交即通過評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `3` / `1` / `2` / `3` | `NO` / `YES` / `YES` | `NO` / `YES` / `YES` | 驗證餘數為 `1` 、 `2` 、 `0` 三種基本情況 |
| **Boundary case** | `3` / `4` / `5` / `6` | `NO` / `YES` / `YES` | `NO` / `YES` / `YES` | 驗證週期為 $3$ 的連續整數輸出規律 |
| **Edge case** | `1` / `1000000000000000000000` | `NO` | `NO` | 測試遠超 `long long` 範圍的超大整數（ `sum = 1` ） |
| **Stress case** | 多組大位數整數測資 | 皆在毫秒內精確輸出 `YES` / `NO` | Accepted | 驗證字串位數和演算法在完整測資下的效能與安全性 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | 直接對 `int` 取模 `x % 3` | 用 `string` 讀入並累加各位數字總和 `sum` 取模 `3` |
| **Edge Cases** | 超過 10 位數即發生溢位 | 完全支援任意長度大數 |
| **Output Handling** | 大數溢位後輸出錯誤 | 嚴格輸出全大寫 `YES` 或 `NO` |
| **Complexity** | $O(T)$ （有溢位風險） | $O(\sum L)$ 時間、 $O(L)$ 空間 |
| **Code Quality** | 整數型別位寬不足 | 善用同餘性質防溢位、結構極簡、一次通過評測 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 在動手前透過同餘定理把「串接數是否為 3 的倍數」化簡為 `N % 3 == 1` ，同時保險使用 `string s` 計算各位數字總和 `sum` 來防範大數溢位，讓程式碼僅 20 行便一次通過評測。
- **學到的教訓（Lesson learned）：** 凡是遇到與「除以 3 或 9 的餘數」相關的數論題，永遠優先想到「字串讀入 + 各位數字加總」，既簡潔又完全免疫整數溢位。
- **下一步行動（Next action）：** 未來解模 $3$ 或模 $9$ 的數論規律題時，直接套用 `string` 位數和 + 餘數週期分類的標準做法；並順手清理未使用的 `#include <vector>` 與 `#include <algorithm>` 標頭檔。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| Week16_03 - Is it multiple of 3? | Gemini | 協助將一次 AC 的同餘數論推導、字串位數和邏輯與複雜度分析整理成標準報告格式 | 親自獨立撰寫 C++ 程式碼並於首次提交即通過 Accepted 評測 |

---
