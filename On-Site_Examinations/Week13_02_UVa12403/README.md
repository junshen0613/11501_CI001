# Code Review Report: UVa 12403 - Save Setu

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 12403
- **Problem Title:** Save Setu
- **Problem Link:** https://onlinejudge.org/external/124/12403.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期未依指令類型條件讀取參數的未完成草稿與最終 AC 版本）
- **Source Code (Final/Accepted):** [src/UVa12403.cpp](src/UVa12403.cpp)
- **Review Date:** 2026-12-01

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 第一行包含一個正整數 $T$ （ $1 \le T \le 100$ ），代表接下來的操作指令總數。隨後的 $T$ 行中，每一行皆為以下兩種格式之一：
    1. `donate K` ：代表收到一筆金額為 $K$ 的捐款（ $100 \le K \le 10^5$ ）。
    2. `report` ：代表要求查詢目前為止累積的捐款總金額。
- **預期輸出是什麼？（What is the expected output?）**
  - 每當遇到一行 `report` 指令時，輸出一行單一整數，代表自開始以來所有 `donate` 指令累積的總金額；遇到 `donate` 指令時不需要輸出任何內容。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 總操作次數最多 $100$ 次，每次捐款上限為 $100,000$ ，因此總累積金額上限為 $100 \times 100,000 = 10,000,000$ （ $10^7$ ），在 32 位元有號整數 `int` （上限約 $2.14 \times 10^9$ ）的儲存範圍內完全安全，不會發生整數溢位。
  - 兩種指令的參數個數不同（ `donate` 後面有金額， `report` 後面沒有參數），必須先判斷指令名稱再決定是否讀取金額。
- **核心解決任務？（What is the core task you must solve?）**
  - 依序讀取 $T$ 道指令，維護全域累加器 `sum` ，遇到 `donate` 時解析金額並累加，遇到 `report` 時輸出當前 `sum` 。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 題意單純是一個狀態累加模擬（State Accumulation）：維護一個初始值為 `0` 的總金額變數 `sum` ，讀入指令字串 `s1` 後，若是 `"donate"` 就讀取後方的數字字串 `s2` 並轉成整數加進 `sum` ，若是 `"report"` 就印出 `sum` 。
- **一開始注意到的困難、風險或模糊之處？**
  - 需要注意兩個細節：第一，不可在迴圈開頭無條件寫 `cin >> s1 >> s2;` ，因為當指令為 `report` 時後面沒有第二個參數，強行讀取會把下一行的指令名稱誤讀為 `s2` 導致整份測資錯位；第二，捐款金額上限雖為 $10^5$ ，仍須確認總和上限 $10^7$ 不會超出 `int` 範圍。
- **為什麼最初的草稿尚未完整？**
  - 無條件讀取兩個字串 `cin >> s1 >> s2` 的草稿會在遇到第一個 `report` 指令時就讀取錯位，無法通過多筆操作測資。

### Final Strategy
- **最終採用什麼方法？**
  - 在 `main()` 中讀取操作筆數 `n` 並初始化 `int sum = 0;` ；進入 `for (int i = 0; i < n; i++)` 迴圈後，先執行 `cin >> s1;` 讀取指令名稱：
    1. 若 `s1 == "donate"` ：才執行 `cin >> s2;` 讀取金額字串，並透過十進位累加迴圈 `num = num * 10 + (s2[j] - '0')` 轉為整數後加入 `sum += num;` 。
    2. 若 `s1 == "report"` ：直接輸出 `cout << sum << "\n";` 。
- **為什麼這個方法有效？**
  - 條件式讀取 `cin >> s2` 嚴格配合兩種指令的 token 數量差異，徹底避免跨行誤讀；手寫十進位字串轉整數迴圈（Horner's method）直接利用 ASCII 差值 `s2[j] - '0'` 完成轉換，不依賴額外標頭檔（僅需 `<iostream>` ）且時間為 $O(\vert{}s_2\vert{})$ ，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 在任何 `donate` 之前就先執行 `report` （此時 `sum` 為初始值 `0` ，應輸出 `0` ）、連續多次 `report` （每次皆輸出相同的累積金額，不可歸零 `sum` ）、單筆最大捐款 `100000` ，以及連續 `100` 筆最大捐款達到總和 `10000000` 。

### Complexity Analysis
- **Time Complexity:** 每道指令 $O(L)$ （ $L \le 6$ 為金額字串位數，實務上為常數時間 $O(1)$ ），總計 $T$ 道指令為 $O(T)$ （ $T \le 100$ ）。
- **Space Complexity:** $O(1)$ ，僅使用常數個整數變數 `n, sum, i, num, j` 與短字串 `s1, s2` 。
- **Explanation:** 在 $T \le 100$ 且總金額上限 $10^7$ 的條件下，執行時間與記憶體皆為最小常數級別。

---

## 4. Pseudocode
```text
START
1. 讀取指令總數 n (若失敗則結束)
2. 初始化累積捐款總額 sum = 0
3. FOR i = 0 TO n - 1:
4.     讀取指令名稱 s1
5.     IF s1 == "donate" THEN
6.         讀取金額字串 s2
7.         初始化 num = 0
8.         FOR j = 0 TO s2.size() - 1:
9.             num = num * 10 + (s2[j] - '0')
10.        END FOR
11.        sum = sum + num
12.    ELSE IF s1 == "report" THEN
13.        輸出 sum 並換行
14.    END IF
15. END FOR
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期無條件一次讀取兩個 token 的草稿)
```cpp
#include <iostream>
#include <string>
using namespace std;

// 撰寫過程中的未完成草稿：迴圈開頭直接寫 cin >> s1 >> s2，遇到無參數的 report 指令時會誤讀下一行指令
int main() {
    int n, sum = 0;
    cin >> n;
    for (int i = 0; i < n; i++) {
        string s1, s2;
        cin >> s1 >> s2; // report 指令沒有第二個參數，會導致後續輸入全數錯位
        if (s1 == "donate") sum += stoi(s2);
        else cout << sum << "\n";
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿假設每行都有兩個欄位，但 `report` 指令只有一個單字，導致執行 `cin >> s2` 時會把下一行指令吞掉；改為先讀取 `s1` 、確認 `s1 == "donate"` 後才讀取 `s2` 並轉整數累加後，首次提交即通過評測。

### Correct Code (First Submission Accepted)
```cpp
#include <iostream>
using namespace std;

int main()
{
	int n;
	if (!(cin >> n))return 0;
	int sum = 0;
	for (int i = 0; i < n; i++) {
		string s1, s2;
		cin >> s1 ;
		if (s1 == "donate") {
			cin >> s2;
			int num = 0;
			for (int j = 0; j < s2.size(); j++) {
				num = num * 10 + (s2[j] - '0');
			}
			sum += num;
		}
		else if (s1 == "report") {
			cout << sum << "\n";
		}
	}
	return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 僅在 `s1 == "donate"` 分支內讀取參數 `s2` ，嚴格匹配指令語法；透過 `num = num * 10 + (s2[j] - '0')` 精確解析十進位正整數並維護單調遞增的累積總額 `sum` ，在 `report` 時即時輸出，首次提交即通過 UVa 官方評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `4` / `donate 1000` / `report` / `donate 500` / `report` | `1000` / `1500` | `1000` / `1500` | 驗證官方範例的捐款累加與多次查詢輸出 |
| **Boundary case** | `3` / `report` / `donate 100` / `report` | `0` / `100` | `0` / `100` | 測試初始零元時即查詢（輸出 `0` ）與最小捐款金額 `100` |
| **Edge case** | `4` / `donate 100000` / `report` / `report` / `donate 100000` | `100000` / `100000` | `100000` / `100000` | 驗證連續兩次 `report` 不會重置 `sum` 以及單筆最大捐款解析 |
| **Stress case** | `99` 筆 `donate 100000` 後接 `1` 筆 `report` | `9900000` | Accepted | 驗證 $T = 100$ 上限下總金額接近 $10^7$ 時的 `int` 安全性與效能 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交至 UVa Online Judge 即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | 無條件執行 `cin >> s1 >> s2` | 先讀 `s1` ，僅當 `s1 == "donate"` 時才讀 `s2` 並手寫十進位轉換 |
| **Edge Cases** | 遇到 `report` 會誤吞下一行指令 | 完美處理無參數的 `report` 、初始 `0` 元查詢與連續多次查詢 |
| **Output Handling** | 輸入錯位導致輸出錯誤 | 精確在每次 `report` 時輸出當前累積總額 |
| **Complexity** | $O(T)$ （未完成） | $O(T)$ 時間、 $O(1)$ 空間 |
| **Code Quality** | 忽略變長指令格式差異 | 僅需 `<iostream>` 、手動字串轉整數清晰可控、一次過關 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 動手前就區分出兩種指令的參數數量不同（ `donate` 有 2 個 token、 `report` 只有 1 個 token），因此先讀指令名稱 `s1` 再依分支讀取參數 `s2` ；同時手寫 `num = num * 10 + (s2[j] - '0')` 完成字串轉整數，清楚掌握每一步數值變化並確認總金額上限 $10^7$ 不會溢位，讓程式一次提交即過關。
- **學到的教訓（Lesson learned）：** 在模擬指令列（Command-driven simulation）題型中，不同指令往往帶有不同數量的參數，標準寫法永遠是「先讀指令關鍵字 `cmd` ，再在各自的 `if / else if` 分支內讀取該指令專屬的參數」。
- **下一步行動（Next action）：** 未來解指令模擬題或字串轉數字題時，延續「先讀指令再分支讀參數」與霍納法則字串轉整數的簡潔寫法。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 12403 - Save Setu | Gemini | 協助將一次 AC 的變長指令讀取邏輯、手寫字串轉整數與複雜度分析整理成標準報告格式 | 親自獨立撰寫 C++ 程式碼並於首次提交即通過 UVa Online Judge Accepted 評測 |

---
