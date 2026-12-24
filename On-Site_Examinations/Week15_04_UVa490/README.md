# Code Review Report: UVa 490 - Rotating Sentences

## 1. Problem Information
- **Platform:** UVa
- **Problem ID:** 490
- **Problem Title:** Rotating Sentences
- **Problem Link:** https://onlinejudge.org/external/4/490.pdf
- **Language / Version:** C++ (C++17)
- **Submission Result:** Accepted (First Submission AC)
- **Source Code (Initial/Fail):** N/A（本題首次提交即取得 Accepted，無退件之 Fail Code；第 5 節對照撰寫初期未對短行補空白且外層未記錄 `maxline` 的未完成草稿與最終完整 AC 版本）
- **Source Code (Final/Accepted):** [src/UVa490.cpp](src/UVa490.cpp)
- **Review Date:** 2026-12-15

---

## 2. Problem Statement in My Own Words
- **輸入是什麼？（What is the input?）**
  - 多行英文文字（最多 $100$ 行，每行最多 $100$ 個字元，且每行長度可能不同），持續讀取直到檔案結尾（EOF）。每一行可能包含英文字母、數字、標點符號與空白字元。
- **預期輸出是什麼？（What is the expected output?）**
  - 將整篇輸入文字視為一個二維文字區塊，**順時針旋轉 $90^\circ$** 後輸出：
    - 原本的**最後一行**會變成旋轉後的**第一欄**（最左邊）。
    - 原本的**第一行**會變成旋轉後的**最後一欄**（最右邊）。
    - 旋轉後總共有 `maxline` 行（其中 `maxline` 為所有輸入行中的最大字元長度）。
- **主要規則與限制條件？（What is the main rules or constraints?）**
  - 輸入句子包含空白字元，必須使用 `getline(cin, s)` 逐行讀取整行，不可使用 `cin >> s` 。
  - 各行句子長度不一，當輸出到第 `j` 欄時，如果某一行 `lines[i]` 的長度小於等於 `j` （即該位置沒有字元），必須補輸出一個**空白字元 `' '`**，否則右側欄位的字元會向左偏移導致排版錯亂。
- **核心解決任務？（What is the core task you must solve?）**
  - 讀入所有行並記錄最大行長度 `maxline` ，接著以外層 `j = 0 .. maxline - 1` 、內層 `i = lines.size() - 1 .. 0` 的順序走訪，若 `j < lines[i].size()` 則輸出該字元，否則輸出空白 `' '` 。

---

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts
- **最初的想法是什麼？**
  - 把原本由上到下排列的句子 `lines[0], lines[1], ..., lines[R - 1]` 順時針旋轉 $90^\circ$ ，在座標映射上就是：
    - 輸出第 `j` 行（ $0 \le j < \text{maxline}$ ）依序由「所有原句子的第 `j` 個字元」組成。
    - 順序則是從**最後一句** `i = R - 1` 讀回**第一句** `i = 0` 。
  - 因此不需要另外宣告一個二維字元陣列來搬移資料，只要用雙層迴圈直接照目標順序輸出 `lines[i][j]` 即可。
- **一開始注意到的困難、風險或模糊之處？**
  - 本題有兩個常見陷阱：第一，若某一句 `lines[i]` 比較短（ `j >= lines[i].size()` ），絕不能直接跳過（ `continue` ），必須輸出一個空白字元 `' '` 佔位，才能維持右側原本較早出現句子的對齊位置；第二，使用 `s.size()` （無號型別 `size_t` ）與 `int` 比較大小時，明確加上 `(int)` 強制轉型可以避免編譯器警告與負數溢位風險。
- **為什麼最初的草稿尚未完整？**
  - 未對短行補輸出 `' '` 或使用 `cin >>` 讀取單字的草稿，會遺失句中空白並使旋轉後的文字無法正確直欄對齊。

### Final Strategy
- **最終採用什麼方法？**
  - 宣告 `vector<string> lines;` 與 `int maxline = 0;` ，透過 `while (getline(cin, s))` 讀取每一行並 `push_back(s)` ，同步更新 `if ((int)s.size() > maxline) maxline = s.size();` ；輸出階段以外層迴圈 `for (int j = 0; j < maxline; j++)` 枚舉字元欄位，內層迴圈 `for (int i = (int)lines.size() - 1; i >= 0; i--)` 由最後一行往回走訪到第 `0` 行：若 `j < lines[i].size()` 輸出 `lines[i][j]` ，否則輸出 `' '` ，每輪 `j` 結束後輸出換行符號 `"\n"` 。
- **為什麼這個方法有效？**
  - 順時針旋轉 $90^\circ$ 的索引公式 `(i, j) -> (j, R - 1 - i)` 與雙層迴圈走訪順序完全吻合；`if (j < lines[i].size())` 既防止了字串越界讀取，也精準在短行缺字處補齊空白字元，且無需額外配置第二個二維矩陣，因此首次提交即順利取得 Accepted。
- **考慮了哪些邊界條件（Edge cases）？**
  - 只有單一一行輸入（旋轉成垂直一欄）、所有行皆為空行（ `maxline = 0` ，不輸出多餘換行）、第一行很長而最後一行很短（驗證短行缺字處是否確實補滿空白 `' '` ），以及包含標點與多重空白的句子。

### Complexity Analysis
- **Time Complexity:** $O(R \cdot C)$ ，其中 $R$ 為輸入行數（ $R \le 100$ ）， $C$ 為最大行長度 `maxline` （ $C \le 100$ ）。
- **Space Complexity:** $O(\sum \vert{}lines[i]\vert{}) \le O(R \cdot C)$ ，僅用於儲存原始輸入句子 `vector<string> lines` 。
- **Explanation:** 最多 $100 \times 100 = 10,000$ 個字元位置，雙層迴圈直接輸出無額外矩陣拷貝，執行時間極短。

---

## 4. Pseudocode
```text
START
1. 宣告字串陣列 lines, 字串 s, 最大行長度 maxline = 0
2. WHILE 成功讀取一整行字串 s (直到 EOF):
3.     將 s 加入 lines 尾端
4.     IF (int)s.size() > maxline THEN
5.         maxline = s.size()
6.     END IF
7. END WHILE
8. FOR j = 0 TO maxline - 1:
9.     FOR i = lines.size() - 1 DOWN TO 0:
10.        IF j < lines[i].size() THEN
11.            輸出 lines[i][j]
12.        ELSE
13.            輸出空白字元 ' '
14.        END IF
15.    END FOR
16.    輸出換行符號
17. END FOR
END
```

---

## 5. Fail Code vs Correct Code

### Initial Incomplete Draft (本題首次提交即 AC，此為撰寫初期短行直接略過未補空白的草稿)
```cpp
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 撰寫過程中的未完成草稿：當 j >= lines[i].size() 時未補輸出空白 ' '，導致後續欄位字元向左錯位
int main() {
    vector<string> lines;
    string s;
    int maxline = 0;
    while (getline(cin, s)) {
        lines.push_back(s);
        if ((int)s.size() > maxline) maxline = s.size();
    }
    for (int j = 0; j < maxline; j++) {
        for (int i = (int)lines.size() - 1; i >= 0; i--) {
            if (j < lines[i].size()) {
                cout << lines[i][j];
            }
            // 缺少 else { cout << ' '; }
        }
        cout << "\n";
    }
    return 0;
}
```

**Why it was incomplete:**
- **未完成之處：** 該草稿在某一行長度不足時直接跳過不輸出任何字元，造成同一列中較右方句子的字元全部向左擠壓跑位；補上 `else { cout << ' '; }` 後即可精確維持旋轉後的直欄對齊，首次提交即通過評測。

### Correct Code (First Submission Accepted)
```cpp
#include <iostream>
#include <vector>
#include<string>
#include<algorithm>
using namespace std;
int main()
{
    vector<string>lines;
    string s;
    int maxline = 0;
    while (getline(cin, s)) {
        lines.push_back(s);
        if ((int)s.size() > maxline) {
            maxline = s.size();
        }
    }
    for (int j = 0; j < maxline; j++) {
        for (int i = (int)lines.size() - 1; i >= 0; i--) {
            if (j < lines[i].size()) {
                cout << lines[i][j];
            }
            else {
                cout << ' ';
            }
        }
        cout << "\n";
    }
    return 0;
}
```

**Why it works:**
- **關鍵不變量與推論：** 透過 `getline` 完整保留每行文字與空白並記錄 `maxline` ，外層 `j` 與內層倒序 `i` 嚴格實現順時針 $90^\circ$ 旋轉座標映射，並以 `else { cout << ' '; }` 保證每個短行缺字位置皆精確佔位，首次提交即通過 UVa 官方評測獲得 Accepted。

---

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
| :--- | :--- | :--- | :--- | :--- |
| **Normal case** | `Rene Decartes once said,` / `"I think, therefore I am."` | `"R` / `Ie` / ` n` / ... （順時針旋轉 90 度兩欄對齊） | 與預期輸出完全一致 | 驗證官方範例兩句長度不同時的順時針旋轉與短行補空白 |
| **Boundary case** | `ABC` （單一行輸入） | `A` / `B` / `C` | `A` / `B` / `C` | 測試僅有一行時正確轉為垂直單欄輸出 |
| **Edge case** | `Hello!` / `Hi` （首行長、末行短） | `HH` / `ie` / ` l` / ` l` / ` o` / ` !` | 與預期輸出完全一致 | 驗證末行較短時左側缺字處補齊空白字元 `' '` |
| **Stress case** | 多行長度達 `100` 字元之滿載測資 | 旋轉後全部欄位精確對齊無錯位 | Accepted | 驗證 $100 \times 100$ 上限下雙層迴圈的執行效率與安全性 |

- **關於評測結果的說明：** 本題在本地測試上述測資無誤後，首次提交至 UVa Online Judge 即獲得 Accepted，無任何退件或修正紀錄。

---

## 7. Difference and Reflection

### Key Differences
| Item | Initial Incomplete Draft | Correct Code (First-Submission AC) |
| :--- | :--- | :--- |
| **Logic** | 短行缺字時直接略過不印 | 短行缺字時於 `else` 分支補印空白字元 `' '` |
| **Edge Cases** | 不同長度句子旋轉後欄位向左錯位 | 完美對齊所有長短不一的句子與空白 |
| **Output Handling** | 輸出排版歪斜 | 嚴格維持順時針旋轉 $90^\circ$ 的矩形對齊格式 |
| **Complexity** | $O(R \cdot C)$ （排版錯誤） | $O(R \cdot C)$ 時間、 $O(R \cdot C)$ 空間 |
| **Code Quality** | 缺少佔位空白邏輯 | 轉型 `(int)` 安全、無需額外二維陣列搬移、一次過關 |

### Reflection
- **成功一次 AC 的關鍵（Design choice）：** 在動手前先確認順時針旋轉 $90^\circ$ 的走訪順序是「外層 `j` 由 `0` 到 `maxline - 1` 、內層 `i` 由最後一行 `lines.size() - 1` 倒數回 `0` 」，並確保在 `j >= lines[i].size()` 時補印空白字元 `' '` 佔位，同時對 `s.size()` 與 `lines.size()` 加上 `(int)` 轉型，讓程式碼一次通過評測。
- **學到的教訓（Lesson learned）：** 處理二維文字旋轉或轉置輸出時，並不需要額外開一個填滿空白的二維陣列，只要記錄最大行寬 `maxline` 並在輸出迴圈內用 `if (j < lines[i].size())` 動態判斷「印字元或補空白」，既省記憶體又直觀。
- **下一步行動（Next action）：** 未來解文字矩陣旋轉、直欄排版或長短不一字串對齊題時，延續 `vector<string>` + `maxline` + 倒序雙層迴圈動態補空白的標準模板。

---

## 8. AI Usage Disclaimer
- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record
| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
| :--- | :--- | :--- | :--- |
| UVa 490 - Rotating Sentences | Gemini | 協助將一次 AC 的順時針旋轉座標映射、短行補空白邏輯與複雜度分析整理成標準報告格式 | 親自獨立撰寫 C++ 程式碼並於首次提交即通過 UVa Online Judge Accepted 評測 |

---
