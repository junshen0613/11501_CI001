# Code Review Report: UVa 10922 - 2 the 9s

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 10922
- **Problem Title:** 2 the 9s
- **Problem Link:** https://onlinejudge.org/external/109/10922.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期試圖使用整數型別讀入並將 `degree` 誤設為 `0` 的未完成草稿與最終字串位數和 AC 版本）
- **Source Code (Final/Accepted):** [src/UVa10922.cpp](src/UVa10922.cpp)
- **Review Date:** 2026-12-08

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 多行測試資料，每一行包含一個正整數 $N$ ，其位數最多可達 $1000$ 位數（即 $N < 10^{1000}$ ）。當讀取到單獨一個 `"0"` 時代表輸入結束，不需要處理或輸出該行。
- **預期輸出是什麼？（What is the expected output?）**
  - 針對每一組非 `"0"` 的整數，判斷該數是否為 $9$ 的倍數，並依格式輸出：
    - 若不是 $9$ 的倍數：`N is not a multiple of 9.`
    - 若是 $9$ 的倍數：`N is a multiple of 9 and has 9-degree D.`
    其中 `D` 代表重複執行「將各位數字相加」直到結果只剩個位數（即等於 `9` ）所需的步數（9-degree），且 `N` 必須與輸入的原始數字字串完全一致。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 輸入數值最高達 $1000$ 位數，遠超 64 位元整數 `long long` 的範圍，必須使用 `string` 讀入。
  - **9-degree 的定義：** 即使原始數字本身就是個位數 `9` ，仍算作執行了 1 次判斷步驟，因此 `9` 的 9-degree 為 `1` （而非 `0` ）；若數字 `99` 各位數字和為 `18` （第 1 步），再相加得 `9` （第 2 步），則 `99` 的 9-degree 為 `2` 。
- **核心解決任務？（What is the core task you must solve?）**
  - 以字串讀取超大整數直到 `"0"` 為止，計算初次位數總和 `sum` 判斷是否為 $9$ 的倍數，若是則以 `degree = 1` 為起點重複縮減至 `sum <= 9` 並輸出結果。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 根據數論中的「9 的倍數判別法」，因為 $10 \equiv 1 \pmod 9$ ，一個大數能被 $9$ 整除若且唯若其各位數字總和能被 $9$ 整除。因此以 `string s` 讀入大數，先把所有字元 `s[i] - '0'` 加總成 `sum` ；只要 `sum <= 9` 且是 9 的倍數，它就一定等於 `9` ，而最大的 $1000$ 位數各位全為 `9` 時，`sum` 上限也只有 $9000$ ，完全落在 `int` 安全範圍內。
- **一開始注意到的困難、風險或模糊之處？**
  - 本題最容易出錯的細節在於 `degree` 的初始值與 `while` 迴圈條件：如果把 `degree` 設成 `0` ，那麼當輸入為 `"9"` 或 `"18"` 時，會因為少算第一輪字串相加而各少算 `1` ；因此必須先算出字串位數和 `sum` ，確認 `sum % 9 == 0` 後將 `degree` 初始化為 `1` ，再以 `while (sum > 9)` 處理後續整數層級的位數相加。
- **為什麼最初的草稿尚未完整？**
  - 若使用 `long long` 直接讀取大數會立刻在超過 19 位數的測資溢位；若 `degree` 初值設為 `0` 則會使所有 9 的倍數測資 9-degree 少 1。

### Final Strategy
- **最終採用什麼方法？**
  - 使用 `while (cin >> s && s != "0")` 讀取測資；先以迴圈計算 `sum += s[i] - '0'` ，若 `sum % 9 != 0` 則輸出 `s << " is not a multiple of 9.\n"` 並 `continue` ；否則初始化 `int degree = 1;` ，在 `while (sum > 9)` 迴圈內將 `sum` 的各位數字拆解加總至 `nextsum` ，更新 `sum = nextsum;` 並執行 `degree++;` ，最後輸出 `s << " is a multiple of 9 and has 9-degree " << degree << ".\n"` 。
- **為什麼這個方法有效？**
  - 第一次從 `string s` 加總成 `sum` 對應 `degree = 1` ，之後每一次 `sum > 9` 代表尚未縮減為單一數字 `9` ，每執行一次位數和縮減即 `degree++` ；由於 $9000 \rightarrow 9$ 最多只需幾步，時間極短且完全沒有大數溢位問題，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 終止條件 `"0"` （不輸出任何結果）、單一數字 `"9"` （ `sum = 9` 不進 `while (sum > 9)` 迴圈，輸出 `9-degree 1` ）、單位非 9 倍數（如 `"1"` ～ `"8"` ）、多步縮減的大數（如 `999999999999999999999` 有 21 個 `9` ， `sum = 189 -> 18 -> 9` ，輸出 `9-degree 3` ）。

### Complexity Analysis
- **Time Complexity:** 每組測資 $O(L)$ （ $L$ 為數字位數， $L \le 1000$ ；後續整數縮減最多執行 $O(\log L)$ 次，實務上不超過 3 次），總計 $T$ 組測資為 $O(T \cdot L)$ 。
- **Space Complexity:** $O(L)$ ，僅使用長度為 $L$ 的 `string s` 與常數個整數變數。
- **Explanation:** 對於最多 $1000$ 位數的輸入，單趟掃描加總與極少次整數縮減可在微秒級時間內完成。

---

## 4. Pseudocode
```text
START
1. WHILE 成功讀取字串 s 且 s != "0":
2.     初始化 sum = 0
3.     FOR i = 0 TO s.size() - 1:
4.         sum = sum + (s[i] - '0')
5.     END FOR
6.     IF sum % 9 != 0 THEN
7.         輸出 s + " is not a multiple of 9." 並換行
8.         CONTINUE
9.     END IF
10.    初始化 degree = 1
11.    WHILE sum > 9:
12.        初始化 nextsum = 0
13.        WHILE sum > 0:
14.            nextsum = nextsum + (sum % 10)
15.            sum = sum / 10
16.        END WHILE
17.        sum = nextsum
18.        degree = degree + 1
19.    END WHILE
20.    輸出 s + " is a multiple of 9 and has 9-degree " + degree + "." 並換行
21. END WHILE
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期使用 `long long` 且 `degree` 初始為 `0` 的草稿)
```cpp
#include <iostream>
using namespace std;

// 撰寫過程中的未完成草稿：long long 無法容納 1000 位數，且 degree 從 0 開始會少算第一輪位數和
int main() {
    long long n;
    while (cin >> n && n != 0) {
        if (n % 9 != 0) {
            cout << n << " is not a multiple of 9.\n";
            continue;
        }
        int degree = 0; // 應為 1，否則輸入 9 時會誤輸出 9-degree 0
        while (n > 9) {
            int sum = 0;
            while (n > 0) {
                sum += n % 10;
                n /= 10;
            }
            n = sum;
            degree++;
        }
        cout << n << " is a multiple of 9 and has 9-degree " << degree << ".\n";
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿受限於 `long long` 僅約 19 位數無法處理 $1000$ 位大數，且 `degree` 設為 `0` 會使所有測資少算 1 階，加上迴圈中直接修改 `n` 會遺失原本要輸出的數值；改用 `string s` 、 `degree = 1` 與獨立變數 `sum` 後首次提交即通過評測。

### Correct Code (First Submission Accepted)
```cpp
#include <iostream>
#include<vector>
#include<string>
using namespace std;
int main()
{
    string s;
    while (cin >> s && s != "0") {
        int sum = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            sum += s[i] - '0';
        }
        if (sum % 9 != 0) {
            cout << s << " is not a multiple of 9.\n";
            continue;
        }
        int degree = 1;
        while (sum > 9) {
            int nextsum = 0;
            while (sum > 0) {
                nextsum += sum % 10;
                sum /= 10;
            }
            sum = nextsum;
            degree++;
        }
        cout <<s<< " is a multiple of 9 and has 9-degree " << degree << ".\n";
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 透過 `string s` 保留原始 $1000$ 位大數並完成第一輪位數和計算（ `degree = 1` ），再利用 $10 \equiv 1 \pmod 9$ 同餘性質快速過濾非 9 倍數；對所有 9 倍數持續以 `while (sum > 9)` 縮減至單一數字 `9` 並累加 `degree` ，首次提交即通過 UVa 官方評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `999999999999999999999` / `9` / `9999999999999999999999999999998` / `0` | `999999999999999999999 is a multiple of 9 and has 9-degree 3.` / `9 is a multiple of 9 and has 9-degree 1.` / `9999999999999999999999999999998 is not a multiple of 9.` | 與預期輸出完全一致 | 驗證官方範例的大數 9-degree 計算、單位數 `9` 與非 9 倍數判斷 |
| **Boundary case** | `9` / `18` / `1` / `0` | `9 is a multiple of 9 and has 9-degree 1.` / `18 is a multiple of 9 and has 9-degree 1.` / `1 is not a multiple of 9.` | 與預期輸出完全一致 | 測試最小 9 倍數 `9` 、 `sum == 9` 不進入第二輪迴圈與 `"0"` 終止條件 |
| **Edge case** | `99` / `198` / `0` | `99 is a multiple of 9 and has 9-degree 2.` / `198 is a multiple of 9 and has 9-degree 2.` | 與預期輸出完全一致 | 驗證 `sum = 18` 需再執行一次位數拆解得到 `9-degree 2` |
| **Stress case** | 包含 $1000$ 位皆為 `'9'` 之超大整數（ `sum = 9000` ） | 精確輸出 `is a multiple of 9 and has 9-degree 2.` | Accepted | 驗證 $1000$ 位數上限下 `sum` 不溢位（最大 `9000` ）且毫秒內完成 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交至 UVa Online Judge 即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | `long long` 讀入且 `degree` 從 `0` 開始 | `string s` 讀入完成第一輪加總， `degree` 從 `1` 開始 |
| **Edge Cases** | 超過 19 位數溢位、輸入 `9` 誤輸出 `9-degree 0` | 完整支援 $1000$ 位大數、 `9` 正確輸出 `9-degree 1` |
| **Output Handling** | 破壞原變數 `n` 導致輸出錯誤數值 | 保留原始字串 `s` 並以 `sum` 進行縮減運算 |
| **Complexity** | 無法處理大數（未完成） | $O(T \cdot L)$ 時間、 $O(L)$ 空間 |
| **Code Quality** | 整數型別位寬不足 | 善用 9 的倍數同餘性質與雙層迴圈縮減、一次過關 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 在動手前先確認題目高達 $1000$ 位數，因此果斷用 `string s` 讀入並保留原字串；同時把「字串各位加總成 `sum` 」視為第 1 步（ `degree = 1` ），後續只需要用一般的 `int` 迴圈處理 `sum > 9` 即可，既簡潔又不會出錯。
- **學到的教訓（Lesson learned）：** 大數題搭配「數位和縮減（Digital root / 9-degree）」時，只要第一輪用字串完成位數加總，數值立刻會從 $10^{1000}$ 急遽縮小到 $9000$ 以內，後續所有步驟都能安全地在 `int` 範圍內完成。
- **下一步行動（Next action）：** 未來解大數整除性或遞迴位數和問題時，延續「 `string` 讀入 + 首輪轉 `int` 位數和 + `degree = 1` 起算」的標準模板。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 10922 - 2 the 9s | Gemini | 協助將一次 AC 的大數位數和縮減邏輯、 `degree = 1` 邊界與複雜度分析整理成標準報告格式 | 親自獨立撰寫 C++ 程式碼並於首次提交即通過 UVa Online Judge Accepted 評測 |

---
