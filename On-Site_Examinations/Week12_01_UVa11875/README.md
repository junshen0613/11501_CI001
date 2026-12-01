# Code Review Report: UVa 11875 - Brick Game

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 11875
- **Problem Title:** Brick Game
- **Problem Link:** https://onlinejudge.org/external/118/11875.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期未排序即直接取中間索引 `s[r / 2]` 的未完成草稿與最終加入 `std::sort` 防護的 AC 版本）
- **Source Code (Final/Accepted):** [src/UVa11875.cpp](src/UVa11875.cpp)
- **Review Date:** 2026-11-24

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 第一行包含一個正整數 $T$ （ $T \le 100$ ），代表測試資料的組數。接下來的 $T$ 行中，每一行的第一個正整數為 $N$ （ $1 < N < 11$ 且 $N$ 必為**奇數**），代表該隊伍的隊員人數；緊接著在同一行有 $N$ 個以空格分隔的正整數，代表各隊員的年齡（年齡介於 `11` 到 `20` 之間）。
- **預期輸出是什麼？（What is the expected output?）**
  - 針對第 $i$ 組測資（從 `1` 開始編號），輸出一行 `Case i: A` ，其中 `A` 代表被選為隊長的隊員年齡。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 隊長的選拔條件為：「隊伍中年齡比隊長大的人數」必須嚴格等於「年齡比隊長小的人數」，因此隊長即為這 $N$ 個年齡的**中位數（Median）**。
  - 題目雖說明輸入年齡通常呈遞增或遞減排列，但為了確保輸入順序為任意排列時依然正確，先進行排序再取中位數最為穩健。
  - 輸出格式必須嚴格遵守 `Case i: ans` ，冒號後方有一個半形空格。
- **核心解決任務？（What is the core task you must solve?）**
  - 針對每組測資讀取 $N$ 個年齡並由小到大排序，取出位於正中央索引 `N / 2` 的中位數年齡，搭配 `Case i: ` 編號輸出。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 因為 $N$ 必定是奇數，且隊長的條件是「年長者人數 $=$ 年輕者人數」，將 $N$ 個年齡由小到大排序後，位於正中央第 $\frac{N - 1}{2}$ 個位置（0-indexed 下即 `r / 2` ）的元素，其左側恰好有 $\frac{N - 1}{2}$ 個較小元素、右側也恰好有 $\frac{N - 1}{2}$ 個較大元素，因此答案就是數列的中位數。
- **一開始注意到的困難、風險或模糊之處？**
  - 若直接假設輸入一定已排序而不呼叫 `std::sort` ，一旦遇到未排序或降序排列的測資（雖然降序時 `r / 2` 仍恰好落在中間，但亂序時就會出錯）便會得到錯誤結果；此外，每行第一個數字 `r` 是「隊員人數」，不可誤當成隊員年齡塞進 `vector` 中，且輸出編號必須從 `1` 開始。
- **為什麼最初的草稿尚未完整？**
  - 未加入 `sort(s.begin(), s.end())` 的草稿對輸入順序有強假設，缺少防禦性排序保障。

### Final Strategy
- **最終採用什麼方法？**
  - 使用 `if (!(cin >> n)) return 0;` 讀取測資筆數，透過 `for (int i = 1; i <= n; i++)` 控管組別編號；每輪先讀入隊員數 `r` 並配置 `vector<int> s(r)` 讀取 $r$ 個年齡，接著呼叫 `sort(s.begin(), s.end());` 由小到大排序，直接取出 `int mid = s[r / 2];` 並輸出 `cout << "Case " << i << ": " << mid << "\n";` 。
- **為什麼這個方法有效？**
  - 在 0-indexed 陣列中，對於任意奇數長度 $r = 2k + 1$ ，整數除法 `r / 2` 精確等於 $k$ ，恰好對應排序後第 $k + 1$ 個元素（中位數）；加入 `sort()` 確保無論輸入為升序、降序或任意亂序皆能得出唯一正確中位數，且在 $N < 11$ 的規模下排序時間幾乎為零，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 最小奇數隊員數 $N = 3$ （索引 `3 / 2 = 1` ，取第 2 個元素）、最大奇數隊員數 $N = 9$ （索引 `9 / 2 = 4` ，取第 5 個元素）、輸入呈遞減排列或亂序排列，以及 `Case i: ` 編號與空格格式。

### Complexity Analysis
- **Time Complexity:** 每組測資 $O(N \log N)$ （ $N < 11$ ，實務上為常數時間 $O(1)$ ），總計 $T$ 組測資為 $O(T \cdot N \log N)$ 。
- **Space Complexity:** $O(N)$ ，使用長度為 $r$ （最多 10）的 `vector<int> s` 儲存單組年齡。
- **Explanation:** 在 $T \le 100$ 且 $N \le 9$ 的限制下，每組測資排序僅需約 $9 \log_2 9 \approx 29$ 次比較，執行速度極快。

---

## 4. Pseudocode
```text
START
1. 讀取測資筆數 n (若讀取失敗則結束)
2. FOR i = 1 TO n:
3.     讀取隊員人數 r
4.     宣告長度為 r 的整數陣列 s 並依序讀入 r 個年齡
5.     將陣列 s 由小到大排序
6.     mid = s[r / 2]
7.     輸出 "Case " + i + ": " + mid 並換行
8. END FOR
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期未呼叫 `sort()` 直接取中間值的草稿)
```cpp
#include <iostream>
#include <vector>
using namespace std;

// 撰寫過程中的未完成草稿：直接取 s[r / 2] 而未先排序，若測資為亂序輸入會輸出錯誤結果
int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int r;
        cin >> r;
        vector<int> s(r);
        for (int j = 0; j < r; j++) cin >> s[j];
        cout << "Case " << i << ": " << s[r / 2] << "\n";
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿假設輸入必然有序，缺少 `sort(s.begin(), s.end())` 的防禦性排序步驟；補上 `sort()` 後無論輸入順序如何皆能精確取出中位數，首次提交即通過評測。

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
    if (!(cin >> n))return 0;
    for (int i = 1; i <= n; i++) {
        int r;
        cin >> r;
        vector<int>s(r);
        for (int j = 0; j < r; j++) {
            cin >> s[j];
        }
        sort(s.begin(), s.end());
        int mid = s[r / 2];
        cout << "Case " << i << ": " << mid << "\n";
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 透過 `sort(s.begin(), s.end())` 建立嚴格單調遞增順序，並利用奇數長度 $r$ 的 0-indexed 中央索引 `r / 2` 精準定位唯一中位數，搭配 `Case i: mid` 格式輸出，首次提交即通過 UVa 官方評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `2` / `5 19 17 16 14 12` / `5 12 14 16 17 18` | `Case 1: 16` / `Case 2: 16` | `Case 1: 16` / `Case 2: 16` | 驗證官方範例的遞減與遞增年齡序列中位數計算與輸出格式 |
| **Boundary case** | `2` / `3 11 15 20` / `9 11 12 13 14 15 16 17 18 19` | `Case 1: 15` / `Case 2: 15` | `Case 1: 15` / `Case 2: 15` | 測試最小人數 $N = 3$ 、最大人數 $N = 9$ 以及年齡上下界 `11` 與 `20` |
| **Edge case** | `1` / `5 18 12 19 14 16` | `Case 1: 16` | `Case 1: 16` | 測試輸入年齡完全未排序（亂序）時 `std::sort` 的正確性 |
| **Stress case** | `100` 組奇數長度滿載測資 | `Case 1` 至 `Case 100` 皆輸出精確中位數 | Accepted | 驗證 $T = 100$ 上限下的執行速度與格式穩定性 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交至 UVa Online Judge 即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | 未排序直接存取 `s[r / 2]` | 先呼叫 `sort(s.begin(), s.end())` 再取 `s[r / 2]` |
| **Edge Cases** | 遇到亂序輸入時中位數計算錯誤 | 完整支援升序、降序、亂序與 $N = 3 \sim 9$ 奇數邊界 |
| **Output Handling** | 編號與格式正確但資料可能未排序 | 嚴格輸出 `Case i: mid` （冒號後留一空格） |
| **Complexity** | $O(N)$ （未排序不完整） | $O(T \cdot N \log N)$ 時間、 $O(N)$ 空間 |
| **Code Quality** | 依賴輸入已排序的假設 | 防禦性排序完備、邏輯簡潔、一次通過評測 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 在閱讀題意時直接將「年長與年輕人數相等」轉化為「中位數」問題，並保險地加上 `sort(s.begin(), s.end())` 消除輸入順序的不確定性；在 0-indexed 陣列下奇數長度 $r$ 的中位數索引就是 `r / 2` ，配合熟悉的 `Case i: ` 格式一次提交即過關。
- **學到的教訓（Lesson learned）：** 即使題目在敘述中暗示資料可能已排序，只要時間複雜度允許（本題 $N < 11$ ），在取中位數或極值前主動呼叫 `std::sort` 是一種成本極低且能百分之百防範亂序邊界的防禦性程式設計習慣。
- **下一步行動（Next action）：** 未來解中位數、順序統計量（Order statistics）或陣列分類題時，延續 `vector` 讀入 + `std::sort` + 精確索引定位的標準流程。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 11875 - Brick Game | Gemini | 協助將一次 AC 的中位數定位邏輯、防禦性排序與複雜度分析整理成標準報告格式 | 親自獨立撰寫 C++ 程式碼並於首次提交即通過 UVa Online Judge Accepted 評測 |

---
