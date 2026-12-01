# Code Review Report: UVa 12250 - Language Detection

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 12250
- **Problem Title:** Language Detection
- **Problem Link:** https://onlinejudge.org/external/122/12250.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期未包含 `UNKNOWN` 預設分支與 `#` 終止條件的未完成草稿與最終完整 AC 版本）
- **Source Code (Final/Accepted):** [src/UVa12250.cpp](src/UVa12250.cpp)
- **Review Date:** 2026-12-01

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 多行測試資料（最多 $2000$ 行），每一行包含一個由大寫英文字母組成的單字（長度不超過 $14$ 個字元，不包含空白）。當讀取到單獨一個 `#` 字元時代表輸入結束，不需要處理或輸出該行。
- **預期輸出是什麼？（What is the expected output?）**
  - 針對第 $i$ 行非 `#` 的字串（從 `1` 開始編號），輸出一行 `Case i: LANGUAGE` ，依據輸入問候語對應輸出所屬語言名稱：
    - `HELLO` $\rightarrow$ `ENGLISH`
    - `HOLA` $\rightarrow$ `SPANISH`
    - `HALLO` $\rightarrow$ `GERMAN`
    - `BONJOUR` $\rightarrow$ `FRENCH`
    - `CIAO` $\rightarrow$ `ITALIAN`
    - `ZDRAVSTVUJTE` $\rightarrow$ `RUSSIAN`
    - 其餘任何字串 $\rightarrow$ `UNKNOWN`
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 終止條件為字串嚴格等於 `"#"` ，遇到後必須立即停止迴圈。
  - 所有六組指定問候語與七種輸出語言標籤均為全大寫英文字母，其中 `ZDRAVSTVUJTE` 拼字較長，不可拼錯；其餘未在表中的字串（即使只差一個字母）一律輸出 `UNKNOWN` 。
  - 輸出格式必須嚴格符合 `Case i: LANGUAGE` （冒號後方有一個半形空格）。
- **核心解決任務？（What is the core task you must solve?）**
  - 持續讀取單字直到遇到 `"#"` 為止，依序遞增測資編號 `count` ，比對六種已知問候語並輸出對應的語言名稱或 `UNKNOWN` 。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 題目只有 6 個固定的全大寫字串對應規則與 1 個預設的 `UNKNOWN` 分支，且輸入單字不含空白、最大長度僅 14 字元；因此直接使用 `while (cin >> s && s != "#")` 讀取每個單字，再以連續的 `if - else if - else` 條件分支逐一比對是最直觀且零額外空間開銷的做法。
- **一開始注意到的困難、風險或模糊之處？**
  - 本題最容易出錯的地方在於字串拼字細節，特別是俄文問候語 `ZDRAVSTVUJTE` （共 12 個字母，注意中間是 `V` 與 `J` ）以及德文 `HALLO` 與英文 `HELLO` 的區分；此外，測資編號 `count` 必須從 `1` 開始且每處理一筆有效字串都要遞增，輸出格式 `Case i: ` 的冒號後方也需留一個空格。
- **為什麼最初的草稿尚未完整？**
  - 僅列出六種語言 `if - else if` 的草稿若缺少最後的 `else` 分支（輸出 `UNKNOWN` ）或未加上 `s != "#"` 終止判斷，將無法正確結束程式或會漏印未知語言測資的結果。

### Final Strategy
- **最終採用什麼方法？**
  - 宣告字串 `string s;` 與測資計數器 `int count = 0;` ，透過 `while (cin >> s && s != "#")` 持續讀入字串；在迴圈內使用 `if - else if - else` 依序比對 `"HELLO"` 、 `"HOLA"` 、 `"HALLO"` 、 `"BONJOUR"` 、 `"CIAO"` 、 `"ZDRAVSTVUJTE"` 與預設 `else` 分支，每次將 `count++` 並輸出 `cout << "Case " << count << ": <LANGUAGE>\n";` 。
- **為什麼這個方法有效？**
  - `cin >> s` 自動讀取不含空白的單一單字，配合短路邏輯 `&& s != "#"` 在讀到終止符號 `#` 的瞬間立即跳出迴圈；7 個互斥的條件分支完整覆蓋所有合法輸入與未知單字，每次比較最多只比對 14 個字元，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 第一行即為 `#` （不進入迴圈、無任何輸出）、不在六種語言內的合法大寫單字（如 `"NIHAO"` 或 `"KONNICHIWA"` ，輸出 `UNKNOWN` ）、拼字極為相近的單字（如 `"HELL"` 或 `"HALLO"` vs. `"HELLO"` ），以及最大 $2000$ 筆測資的編號遞增。

### Complexity Analysis
- **Time Complexity:** 每筆測資 $O(L)$ （ $L \le 14$ ，為常數時間 $O(1)$ ），總計 $T$ 筆測資為 $O(T)$ （ $T \le 2000$ ）。
- **Space Complexity:** $O(1)$ ，僅使用單一字串變數 `s` （長度不超過 14）與整數計數器 `count` 。
- **Explanation:** 最多進行 6 次短字串等值比較即可決定輸出結果，時間與空間皆為嚴格線性／常數級別。

---

## 4. Pseudocode
```text
START
1. 宣告字串 s 與測資編號 count = 0
2. WHILE 成功讀取字串 s 且 s != "#":
3.     count = count + 1
4.     IF s == "HELLO" THEN
5.         輸出 "Case " + count + ": ENGLISH"
6.     ELSE IF s == "HOLA" THEN
7.         輸出 "Case " + count + ": SPANISH"
8.     ELSE IF s == "HALLO" THEN
9.         輸出 "Case " + count + ": GERMAN"
10.    ELSE IF s == "BONJOUR" THEN
11.        輸出 "Case " + count + ": FRENCH"
12.    ELSE IF s == "CIAO" THEN
13.        輸出 "Case " + count + ": ITALIAN"
14.    ELSE IF s == "ZDRAVSTVUJTE" THEN
15.        輸出 "Case " + count + ": RUSSIAN"
16.    ELSE
17.        輸出 "Case " + count + ": UNKNOWN"
18.    END IF
19. END WHILE
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期缺少 `#` 終止條件與 `UNKNOWN` 分支的草稿)
```cpp
#include <iostream>
#include <string>
using namespace std;

// 撰寫過程中的未完成草稿：缺少 s != "#" 終止條件以及未匹配字串時的 else (UNKNOWN) 分支
int main() {
    string s;
    int count = 0;
    while (cin >> s) {
        count++;
        if (s == "HELLO") cout << "Case " << count << ": ENGLISH\n";
        else if (s == "HOLA") cout << "Case " << count << ": SPANISH\n";
        // ... 缺少其餘語言與 UNKNOWN 預設分支
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿沒有在遇到 `"#"` 時跳出迴圈（會把 `#` 當成一筆測資處理），且缺少 `else` 分支處理未知問候語；補齊全部 6 種語言比對、 `UNKNOWN` 預設分支與 `s != "#"` 條件後首次提交即通過評測。

### Correct Code (First Submission Accepted)
```cpp
#include <iostream>
using namespace std;

int main()
{
	string s;
	int count = 0;
	while (cin >> s && s != "#") {
		if (s == "HELLO") {
			count++;
			cout << "Case " << count << ": ENGLISH" << "\n";
		}
		else if (s == "HOLA") {
			count++;
			cout << "Case " << count << ": SPANISH" << "\n";
		}
		else if (s=="HALLO") {
			count++;
			cout << "Case " << count << ": GERMAN" << "\n";
		}
		else if (s=="BONJOUR") {
			count++;
			cout << "Case " << count << ": FRENCH" << "\n";
		}
		else if (s=="CIAO") {
			count++;
			cout << "Case " << count << ": ITALIAN" << "\n";
		}
		else if (s=="ZDRAVSTVUJTE") {
			count++;
			cout << "Case " << count << ": RUSSIAN" << "\n";
		}
		else {
			count++;
			cout << "Case " << count << ": UNKNOWN" << "\n";
		}
	}
	return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 透過 `while (cin >> s && s != "#")` 精準過濾終止符號 `#` ，並以完整互斥的 `if - else if - else` 條件鏈將所有有效單字唯一映射至 7 種輸出標籤之一，配合 `count` 嚴格遞增編號，首次提交即通過 UVa 官方評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `HELLO` / `HOLA` / `HALLO` / `BONJOUR` / `CIAO` / `ZDRAVSTVUJTE` / `#` | `Case 1: ENGLISH` / `Case 2: SPANISH` / `Case 3: GERMAN` / `Case 4: FRENCH` / `Case 5: ITALIAN` / `Case 6: RUSSIAN` | 與預期輸出完全一致 | 驗證官方範例全部六種語言的精確拼字比對與編號格式 |
| **Boundary case** | `#` （首行即終止） | （無任何輸出） | （無任何輸出） | 測試零筆測資直接結束的邊界情況 |
| **Edge case** | `NIHAO` / `HELL` / `hello` / `#` | `Case 1: UNKNOWN` / `Case 2: UNKNOWN` / `Case 3: UNKNOWN` | `Case 1: UNKNOWN` / `Case 2: UNKNOWN` / `Case 3: UNKNOWN` | 驗證未知單字、部分前綴相符及大小寫不符皆正確歸類為 `UNKNOWN` |
| **Stress case** | `2000` 筆混合已知與未知問候語測資 | `Case 1` 至 `Case 2000` 皆在毫秒內精確輸出 | Accepted | 驗證 $T = 2000$ 上限下的執行速度與編號遞增穩定性 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交至 UVa Online Judge 即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | 缺少 `s != "#"` 終止條件且分支不完整 | 完整包含 `s != "#"` 終止判斷與 7 個互斥條件分支 |
| **Edge Cases** | 會將 `#` 誤判為測資，且未知單字無輸出 | 正確忽略 `#` 、將所有未匹配單字歸入 `UNKNOWN` |
| **Output Handling** | 輸出不完整 | 嚴格符合 `Case i: LANGUAGE` （冒號後留一空格） |
| **Complexity** | $O(T)$ （未完成） | $O(T)$ 時間、 $O(1)$ 空間 |
| **Code Quality** | 缺少預設分支與終止防線 | 條件清晰、拼字零誤差（含 `ZDRAVSTVUJTE` ）、一次過關 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 在撰寫字串比對題時，逐字核對題目中的長字串拼字（特別是 `ZDRAVSTVUJTE` 與 `HALLO` ）並確認 `Case i: ` 的空格與大小寫規格，同時使用 `while (cin >> s && s != "#")` 簡潔處理終止訊號，讓程式一次提交即順利通過。
- **程式碼精簡小建議（Code Review Insight）：** 在這份 AC 程式碼中，`count++` 同時出現在每一個 `if / else if / else` 分支裡；未來若將 `count++` 提到進入 `if` 之前只寫一次，就能進一步減少重複程式碼並避免日後新增分支時忘記遞增 `count` 。
- **下一步行動（Next action）：** 未來遇到多分支字串對應題時，維持「先核對長字串拼字、統一在迴圈開頭遞增 `Case` 計數器、補齊 `else` 預設分支」的實作習慣。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 12250 - Language Detection | Gemini | 協助將一次 AC 的字串條件分支邏輯、邊界條件與複雜度分析整理成標準報告格式 | 親自獨立撰寫 C++ 程式碼並於首次提交即通過 UVa Online Judge Accepted 評測 |

---
