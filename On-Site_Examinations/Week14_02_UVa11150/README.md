# Code Review Report: UVa 11150 - Cola

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 11150
- **Problem Title:** Cola
- **Problem Link:** https://onlinejudge.org/external/111/11150.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期未考慮向朋友借空瓶的直接模擬草稿與最終數學閉合公式 AC 版本）
- **Source Code (Final/Accepted):** [src/UVa11150.cpp](src/UVa11150.cpp)
- **Review Date:** 2026-12-08

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 多行測試資料，持續讀取直到檔案結尾（EOF）。每一行包含一個正整數 $N$ （ $1 \le N \le 200$ ），代表一開始購買的可樂瓶數。
- **預期輸出是什麼？（What is the expected output?）**
  - 針對每一組輸入 $N$ ，輸出一行單一整數，代表在「每 $3$ 個空瓶可兌換 $1$ 瓶新可樂」且「允許先向朋友借空瓶、喝完後必須歸還相同數量空瓶」的規則下，最多總共能喝到幾瓶可樂。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 每收集滿 $3$ 個空瓶可免費換得 $1$ 瓶滿裝可樂（喝完後又會產生 $1$ 個空瓶）。
  - 允許向朋友借 $1$ 個或 $2$ 個空瓶湊滿 $3$ 個空瓶進行兌換，但所有兌換結束後手邊必須留有足夠的空瓶歸還給朋友（不可有借無還）。
  - 輸入以 EOF 結束，需使用 `while (cin >> n)` 連續處理所有測資。
- **核心解決任務？（What is the core task you must solve?）**
  - 計算初始擁有 $N$ 瓶可樂且允許合法借還空瓶時的最大飲用總瓶數，並逐行輸出。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 直覺上會想用 `while` 迴圈模擬每次喝完與兌換的過程，再額外分類討論「最後剩下 `2` 個空瓶時借 `1` 瓶」或「最後剩下 `1` 個空瓶時借 `2` 瓶」是否還得出來；但從等價價值守恆的角度分析：每 $3$ 個空瓶換 $1$ 瓶新可樂（內含 $1$ 瓶可樂液體與 $1$ 個新空瓶），代表每 $2$ 個空瓶的淨消耗量就能換取 $1$ 瓶可樂的液體！
- **一開始注意到的困難、風險或模糊之處？**
  - 需要注意「借 $2$ 個空瓶」是否合法：假設最後手上只剩 $1$ 個空瓶，若向朋友借 $2$ 個空瓶湊成 $3$ 個換 $1$ 瓶新可樂，喝完後手上只剩 $1$ 個空瓶，無法還清借來的 $2$ 個空瓶，因此借 $2$ 瓶不可行；反之，若最後手上剩 $2$ 個空瓶，向朋友借 $1$ 個空瓶湊成 $3$ 個換 $1$ 瓶新可樂，喝完後恰剩 $1$ 個空瓶可全數歸還！透過小數值窮舉驗證：
    - $N = 1 \rightarrow 1$ （ $1 \times 3 / 2 = 1$ ）
    - $N = 2 \rightarrow 3$ （ $2 \times 3 / 2 = 3$ ）
    - $N = 3 \rightarrow 4$ （ $3 \times 3 / 2 = 4$ ）
    - $N = 4 \rightarrow 6$ （ $4 \times 3 / 2 = 6$ ）
    - $N = 8 \rightarrow 12$ （ $8 \times 3 / 2 = 12$ ）
  - 所有奇偶數情況皆嚴格等於 $\lfloor \frac{3N}{2} \rfloor$ 。
- **為什麼最初的草稿尚未完整？**
  - 僅模擬「每 $3$ 空瓶換 $1$ 瓶」而未加入借空瓶邏輯的草稿在 $N = 2$ 時只會算出 `2` （少算借 $1$ 瓶換得的那 `1` 瓶），在 $N = 8$ 時只會算出 `11` （正確應為 `12` ）。

### Final Strategy
- **最終採用什麼方法？**
  - 在 `main()` 中使用 `while (cin >> n)` 讀取每組正整數 `n` 直到 EOF，直接利用 C++ 整數除法計算並輸出 `n * 3 / 2` 。
- **為什麼這個方法有效？**
  - 設初始有 $N$ 瓶滿可樂，在可向朋友借 $1$ 個空瓶的前提下，每消耗 $2$ 個空瓶淨額可喝到 $1$ 瓶新可樂，因此總飲用量嚴格為 $N + \lfloor \frac{N}{2} \rfloor = \lfloor \frac{3N}{2} \rfloor$ ；在 $N \le 200$ 範圍內，`n * 3` 最大僅為 $600$ ，完全不會發生 `int` 溢位，且無需任何迴圈模擬即可在 $O(1)$ 時間算出精確解，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 最小輸入 $N = 1$ （無法借 $2$ 瓶歸還，應輸出 `1` ）、偶數邊界 $N = 2$ （借 $1$ 瓶喝完歸還，應輸出 `3` ）、範例測資 $N = 8$ （輸出 `12` ），以及題目上限 $N = 200$ （輸出 `300` ）。

### Complexity Analysis
- **Time Complexity:** 每組測資 $O(1)$ ，總計 $T$ 組測資為 $O(T)$ 。
- **Space Complexity:** $O(1)$ ，僅使用單一整數變數 `n` 。
- **Explanation:** 每筆測資僅執行一次整數乘法與一次整數除法，時間與空間皆為最優的常數級別。

---

## 4. Pseudocode
```text
START
1. WHILE 成功讀取正整數 n (直到 EOF):
2.     輸出 (n * 3) / 2 並換行
3. END WHILE
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期未考慮向朋友借空瓶的直接模擬草稿)
```cpp
#include <iostream>
using namespace std;

// 撰寫過程中的未完成草稿：僅模擬不借空瓶的兌換過程，忽略剩餘 2 個空瓶時可借 1 個空瓶再換 1 瓶的規則
int main() {
    int n;
    while (cin >> n) {
        int total = n, empty = n;
        while (empty >= 3) {
            total += empty / 3;
            empty = empty / 3 + empty % 3;
        }
        cout << total << "\n"; // 輸入 8 時錯誤輸出 11（正確應為 12）
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿沒有模擬「當空瓶數只剩 `2` 個時向朋友借 `1` 個空瓶換新可樂並歸還」的合法操作，導致所有 $N \ge 2$ 且最終餘 `2` 個空瓶的測資均少算 `1` 瓶；改為數學閉合公式 `n * 3 / 2` 後首次提交即通過評測。

### Correct Code (First Submission Accepted)
```cpp
#include <iostream>
using namespace std;
int main()
{
    int n;
    while (cin >> n) {
        cout << n * 3 / 2 << "\n";
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 每次兌換消耗 $3$ 個空瓶並取回 $1$ 個空瓶（淨耗 $2$ 個空瓶得 $1$ 瓶飲料），且當剩餘 $2$ 個空瓶時借 $1$ 瓶兌換後恰剩 $1$ 瓶可歸還，故最大可飲用總瓶數對所有正整數 $N$ 恆等於 $\lfloor \frac{3N}{2} \rfloor$ ，首次提交即通過 UVa 官方評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `8` | `12` | `12` | 驗證官方範例輸入 `8` 的最大飲用瓶數計算 |
| **Boundary case** | `1` / `2` / `200` | `1` / `3` / `300` | `1` / `3` / `300` | 測試最小值 $N = 1$ （不可借 $2$ 瓶）、 $N = 2$ （可借 $1$ 瓶）與上限 $N = 200$ |
| **Edge case** | `3` / `4` / `5` | `4` / `6` / `7` | `4` / `6` / `7` | 驗證連續奇偶數輸入下整數除法截斷 `n * 3 / 2` 的精確性 |
| **Stress case** | 多組涵蓋 `1` 至 `200` 全範圍之連續 EOF 測資 | 全部輸出精確無誤 | Accepted | 驗證 `while (cin >> n)` 與 $O(1)$ 公式在完整測資檔下的穩定性 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交至 UVa Online Judge 即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | 迴圈模擬兌換但遺漏剩餘 2 瓶借 1 瓶的情況 | 直接使用數學閉合公式 `n * 3 / 2` 計算最大飲用總數 |
| **Edge Cases** | $N = 2$ 或 $N = 8$ 等測資少算 1 瓶 | 完整涵蓋 $N = 1$ 至 $N = 200$ 所有奇偶數邊界 |
| **Output Handling** | 輸出值低估 | 精確輸出最大總瓶數 |
| **Complexity** | $O(\log_3 N)$ （不完整） | $O(1)$ per case |
| **Code Quality** | 需多層條件判斷借還瓶 | 僅 8 行程式碼、零迴圈模擬開銷、一次通過評測 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 在動手寫模擬迴圈前，先用紙筆推演 $N = 1, 2, 3, 4, 8$ 的實際兌換與借還過程，驗證借 $2$ 瓶會還不出來、借 $1$ 瓶則恰好能還清，進而發現答案恆為 $\lfloor \frac{3N}{2} \rfloor$ ，用最簡潔的 `n * 3 / 2` 一次通過評測。
- **學到的教訓（Lesson learned）：** 遇到規則明確的循環兌換題（如空瓶換飲料、集點換贈品）時，先分析「每次兌換的淨消耗資源」並代入前幾項小數據驗證邊界借還條件，往往能推導出 $O(1)$ 的整數閉合公式，避免模擬過程中的邊界漏判。
- **下一步行動（Next action）：** 未來解數學規律或資源兌換模擬題時，維持「先手算前 4～5 項小測資驗證公式、確認整數乘法不溢位後直接實作」的解題策略。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 11150 - Cola | Gemini | 協助將一次 AC 的淨消耗不變量推導、借還瓶邊界與複雜度分析整理成標準報告格式 | 親自獨立推導公式並撰寫 C++ 程式碼，於首次提交即通過 UVa Online Judge Accepted 評測 |

---
