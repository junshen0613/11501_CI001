# Code Review Report: UVa 12019 - Doom's Day Algorithm

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 12019
- **Problem Title:** Doom's Day Algorithm
- **Problem Link:** https://onlinejudge.org/external/120/12019.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期未校準星期陣列起始偏移量的未完成草稿與最終直接以 `week[ans % 7]` 對應的 AC 版本）
- **Source Code (Final/Accepted):** [src/UVa12019.cpp](src/UVa12019.cpp)
- **Review Date:** 2026-12-08

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 第一行包含一個正整數 $T$ ，代表測試資料的組數。接下來的 $T$ 行中，每一行包含兩個正整數 $M$ 與 $D$ （ $1 \le M \le 12$ ， $1 \le D \le 31$ ），分別代表 **2011 年**的月份與日期（保證皆為 2011 年的合法日期）。
- **預期輸出是什麼？（What is the expected output?）**
  - 針對每一組日期 $(M, D)$ ，輸出一行該日期在 2011 年對應的英文星期名稱（首字母大寫、其餘小寫：`Monday` 、 `Tuesday` 、 `Wednesday` 、 `Thursday` 、 `Friday` 、 `Saturday` 或 `Sunday` ）。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 年份固定為 **2011 年**（平年，2 月固定只有 $28$ 天，沒有閏日）。
  - 題目給予 2011 年的幾個已知星期基準（Doomsday 錨點，例如 `4/4` 、 `6/6` 、 `8/8` 、 `10/10` 、 `12/12` 皆為 `Monday` ，推回 `1/1` 則為 `Saturday` ）。
  - 輸出字串的拼字與首字母大寫格式必須完全精確（特別注意 `Wednesday` 的拼法）。
- **核心解決任務？（What is the core task you must solve?）**
  - 計算 2011 年 $M$ 月 $D$ 日為該年的第幾天（累積總天數 `ans` ），再利用模 $7$ 同餘運算對應出正確的英文星期字串。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 因為年份固定為 2011 年（平年，各月天數固定為 `31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31` ），不需要套用複雜的蔡勒公式（Zeller's congruence）；只需先算出 $(a, b)$ 是 2011 年的第幾天 `ans` ，再以 2011 年 1 月 1 日（ `ans = 1` ）為星期六（ `Saturday` ）作為基準點取模 $7$ 即可。
- **一開始注意到的困難、風險或模糊之處？**
  - 在使用 `ans % 7` 查表時，最常見的失誤是陣列索引差一格（Off-by-one error）：如果把 `week[0]` 設為 `"Saturday"` ，那麼 `1 月 1 日` （ `ans = 1` ）計算 `1 % 7` 會取到 `week[1]` 而往後偏一天。為了解決這個問題，只要將 `week[0]` 往前推一天設為 `"Friday"` 、 `week[1]` 設為 `"Saturday"` ，就能讓 `week[ans % 7]` 直接命中正確星期，省去 `(ans - 1) % 7` 的減法調整。
- **為什麼最初的草稿尚未完整？**
  - 初期若把 `week[0]` 設為 `"Saturday"` 卻直接寫 `week[ans % 7]` ，會造成所有日期的星期都往後平移一天。

### Final Strategy
- **最終採用什麼方法？**
  - 建立平年每月天數查表陣列 `int days[13] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };` 與校準後的星期字串陣列 `string week[7] = {"Friday","Saturday","Sunday","Monday","Tuesday","Wednesday","Thursday"};` ；每組測資讀入月份 `a` 與日期 `b` 後，初始化 `int ans = b;` ，以迴圈 `for (int i = 1; i < a; i++) ans += days[i];` 累加前 $a - 1$ 個月的總天數，最後直接輸出 `week[ans % 7] << "\n"` 。
- **為什麼這個方法有效？**
  - 透過錨點驗證：`1 月 1 日` （ `ans = 1` ）對應 `week[1 % 7] = week[1] = "Saturday"` ；題目已知 `4 月 4 日` （ $31 + 28 + 31 + 4 = 94$ 天， $94 \bmod 7 = 3$ ）對應 `week[3] = "Monday"` ；`12 月 12 日` （ $346$ 天， $346 \bmod 7 = 3$ ）亦對應 `week[3] = "Monday"` ，所有基準點完全吻合，且單筆運算僅最多執行 11 次加法，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 年初第一天 `1 1` （ `ans = 1` ，輸出 `Saturday` ）、平年 2 月底 `2 28` （ `ans = 59` ， $59 \bmod 7 = 3$ ，輸出 `Monday` ）、3 月 1 日 `3 1` （驗證 2 月正確計為 28 天而非 29 天，輸出 `Tuesday` ），以及年末最後一天 `12 31` （ `ans = 365` ， $365 \bmod 7 = 1$ ，輸出 `Saturday` ）。

### Complexity Analysis
- **Time Complexity:** 每組測資 $O(1)$ （迴圈最多執行 $11$ 次整數加法），總計 $T$ 組測資為 $O(T)$ 。
- **Space Complexity:** $O(1)$ ，僅使用固定長度為 `13` 的整數陣列 `days` 與長度為 `7` 的字串陣列 `week` 。
- **Explanation:** 每筆測資僅進行至多 11 次查表累加與一次取模運算，時間與空間皆為嚴格常數級別。

---

## 4. Pseudocode
```text
START
1. 讀取測資筆數 n
2. 宣告平年各月天數陣列 days[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}
3. 宣告校準後星期陣列 week[7] = {"Friday", "Saturday", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday"}
4. WHILE n > 0 (每次執行後 n 減 1):
5.     讀取月份 a 與日期 b
6.     ans = b
7.     FOR i = 1 TO a - 1:
8.         ans = ans + days[i]
9.     END FOR
10.    輸出 week[ans % 7] 並換行
11. END WHILE
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期未校準 `week[0]` 起始偏移量的草稿)
```cpp
#include <iostream>
#include <string>
using namespace std;

// 撰寫過程中的未完成草稿：將 week[0] 設為 "Saturday" 卻直接使用 ans % 7 索引，導致所有日期偏移一天
int main() {
    int n;
    cin >> n;
    int days[13] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };
    string week[7] = {"Saturday","Sunday","Monday","Tuesday","Wednesday","Thursday","Friday"};
    while (n--) {
        int a, b;
        cin >> a >> b;
        int ans = b;
        for (int i = 1; i < a; i++) ans += days[i];
        cout << week[ans % 7] << "\n"; // ans = 1 (1/1) 會錯誤取到 week[1] ("Sunday")
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿將 `week[0]` 設為 `"Saturday"` 卻直接以 1-indexed 的年度累積天數 `ans` 執行 `ans % 7` ，導致 `1 月 1 日` （ `ans = 1` ）錯誤輸出 `"Sunday"` ；將 `week[0]` 校準為 `"Friday"` （使 `week[1]` 為 `"Saturday"` ）後首次提交即通過評測。

### Correct Code (First Submission Accepted)
```cpp
#include <iostream>
#include<string>
using namespace std;
int main()
{
    int n;
    cin >> n;
    int days[13] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };
    string week[7] = {"Friday","Saturday","Sunday","Monday","Tuesday","Wednesday","Thursday"};
    while (n--) {
        int a, b;
        cin >> a >> b;
        int ans = b;
        for (int i = 1; i < a; i++) {
            ans += days[i];
        }
        cout << week[ans % 7] << "\n";
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 累積總天數 `ans` 為該日期在 2011 年平年中的 1-indexed 序號（ `1` 至 `365` ）；將星期循環陣列 `week` 的第 `1` 格對齊 2011 年第 `1` 天的星期六（第 `0` 格為星期五），使得 `week[ans % 7]` 對全年 365 天均嚴格成立，首次提交即通過 UVa 官方評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `8` / `1 6` / `2 28` / `4 5` / `5 26` / `8 1` / `12 25` / `12 31` / `3 9` | `Thursday` / `Monday` / `Tuesday` / `Thursday` / `Monday` / `Sunday` / `Saturday` / `Wednesday` | 與預期輸出完全一致 | 驗證官方範例多組月份日期計算與星期拼字 |
| **Boundary case** | `3` / `1 1` / `12 31` / `2 28` | `Saturday` / `Saturday` / `Monday` | `Saturday` / `Saturday` / `Monday` | 測試全年首日（ `ans = 1` ）、末日（ `ans = 365` ）與 2 月底平年邊界 |
| **Edge case** | `3` / `3 1` / `4 4` / `10 10` | `Tuesday` / `Monday` / `Monday` | `Tuesday` / `Monday` / `Monday` | 驗證跨越 2 月後的 3 月初天數累計正確性及 Doomsday 基準日 |
| **Stress case** | UVa 官方全年度日期測資檔 | 全部日期輸出精確無誤 | Accepted | 驗證查表累加與取模運算在官方完整測資下的穩定性 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交至 UVa Online Judge 即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | `week[0]` 設為 `"Saturday"` 搭配 `ans % 7` 造成差一天偏移 | 將 `week[0]` 校準為 `"Friday"` 、 `week[1]` 對齊 `"Saturday"` |
| **Edge Cases** | `1 1` （ `ans = 1` ）會輸出錯誤的星期日 | 全年 365 天（含 `1/1` 、 `2/28` 、 `3/1` 、 `12/31` ）均精確對應 |
| **Output Handling** | 所有輸出往後平移一天 | 精確輸出首字母大寫之英文星期名稱 |
| **Complexity** | $O(1)$ （未校準） | $O(T)$ 時間、 $O(1)$ 空間 |
| **Code Quality** | 陣列索引與 1-indexed 天數未對齊 | 查表陣列設計直觀、無需複雜公式、一次通過評測 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 在撰寫查表陣列時，刻意用題目已知的基準日期（例如 `1/1` 為星期六或 `4/4` 為星期一）代入手算 `ans % 7` 的餘數，直接把 `week[0]` 設為 `"Friday"` 來對齊 1-indexed 的年度累積天數 `ans` ，避免掉日期計算題最常見的 Off-by-one 差一天錯誤。
- **學到的教訓（Lesson learned）：** 凡是處理「已知某日是星期幾，求同一年其他日期星期幾」的題目，只要先確認該年是否為閏年並建立 `days[13]` 各月天數表，再用一個已知日期反推 `week[0]` 的基準位置，就能寫出零 bug 且完全不需背誦複雜萬年曆公式的簡潔解法。
- **下一步行動（Next action）：** 未來解日期換算或週期循環題時，維持「建立各月天數查表陣列 + 代入已知錨點驗證 `mod 7` 索引偏移」的標準實作習慣。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 12019 - Doom's Day Algorithm | Gemini | 協助將一次 AC 的平年各月天數累加邏輯、星期偏移校準與複雜度分析整理成標準報告格式 | 親自獨立撰寫 C++ 程式碼並於首次提交即通過 UVa Online Judge Accepted 評測 |

---
