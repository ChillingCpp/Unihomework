# AGENTS.md — Quy ước dự án

> **Bắt buộc:** đọc file này trước khi viết mới hoặc sửa bất kỳ file code nào trong repo.

## 1. Ngôn ngữ và môi trường

- Ngôn ngữ: **C++** (cấu hình clang-format đang đặt `Standard: Cpp11`).
- Biên dịch kiểm tra:

  ```powershell
  g++ -std=c++17 -Wall -Wextra -pedantic <file>.cpp -o <file>.exe
  ```

- Ưu tiên code C-style, không dùng thư viện ngoài nếu không cần thiết.

## 2. Quy tắc code bắt buộc

- **Không dùng OOP**: `struct` chỉ chứa dữ liệu, không chứa hàm; thao tác viết thành hàm tự do.
- **Không dùng `std::vector`** cho bài tập mảng động; dùng `malloc` / `realloc` / `free`.
- Luôn xử lý: cấp phát thất bại, con trỏ `NULL`, mảng rỗng, chỉ số/tham số không hợp lệ, input sai.
- Khi `realloc` thất bại phải giữ nguyên con trỏ cũ, không gán đè rồi `free`.
- **Quy ước ngoặc nhọn ngắn gọn:** nếu khối lệnh trong `{ }` chỉ có **1 câu lệnh** thì được bỏ `{ }` nếu không gây lỗi cú pháp. Câu lệnh viết trên dòng riêng, thụt lề bình thường:

  ```cpp
  if (!nhapPhanSo(b))
      return false;

  for (int i = 0; i < n; ++i)
      printf("%d / %d\n", a[i].t, a[i].m);
  ```

- Vẫn giữ `{ }` khi:
  - Khối có từ 2 câu lệnh trở lên.
  - Khối rỗng.
  - Bỏ ngoặc làm thay đổi ý nghĩa (ví dụ `dangling else`).
  - `switch`, `case`, hoặc khối cần giới hạn phạm vi biến.
- Khi có ngoặc nhọn, đặt theo **Allman** (ngoặc mở ở dòng riêng), theo cấu hình bên dưới.

## 3. Cấu hình `.clang-format`

```yaml
BasedOnStyle: Mozilla
AccessModifierOffset: '-4'
AlignAfterOpenBracket: Align
AlignConsecutiveAssignments: 'true'
AlignConsecutiveDeclarations: 'true'
AlignEscapedNewlinesLeft: 'false'
AlignOperands: 'true'
AlignTrailingComments: 'true'
AllowAllParametersOfDeclarationOnNextLine: 'true'
AllowShortBlocksOnASingleLine: 'false'
AllowShortCaseLabelsOnASingleLine: 'false'
AllowShortFunctionsOnASingleLine: 'false'
AllowShortIfStatementsOnASingleLine: 'false'
AllowShortLoopsOnASingleLine: 'false'
AlwaysBreakAfterDefinitionReturnType: None
AlwaysBreakAfterReturnType: None
AlwaysBreakTemplateDeclarations: 'true'
BreakBeforeBinaryOperators: All
BreakBeforeBraces: Allman
BreakBeforeTernaryOperators: 'true'
BreakConstructorInitializersBeforeComma: 'true'
BreakStringLiterals: 'false'
ColumnLimit: '100'
ConstructorInitializerAllOnOneLineOrOnePerLine: 'false'
ConstructorInitializerIndentWidth: '0'
ContinuationIndentWidth: '4'
Cpp11BracedListStyle: 'false'
DerivePointerAlignment: 'false'
DisableFormat: 'false'
ExperimentalAutoDetectBinPacking: 'true'
IndentCaseLabels: 'true'
IndentWidth: '4'
IndentWrappedFunctionNames: 'false'
JavaScriptQuotes: Single
KeepEmptyLinesAtTheStartOfBlocks: 'false'
Language: Cpp
MaxEmptyLinesToKeep: '2'
NamespaceIndentation: All
ObjCBlockIndentWidth: '4'
ObjCSpaceAfterProperty: 'false'
ObjCSpaceBeforeProtocolList: 'false'
PointerAlignment: Left
ReflowComments: 'true'
SortIncludes: 'false'
SpaceAfterCStyleCast: 'true'
SpaceBeforeAssignmentOperators: 'true'
SpaceBeforeParens: ControlStatements
SpaceInEmptyParentheses: 'false'
SpacesBeforeTrailingComments: '2'
SpacesInAngles: 'false'
SpacesInCStyleCastParentheses: 'false'
SpacesInContainerLiterals: 'false'
SpacesInParentheses: 'false'
SpacesInSquareBrackets: 'false'
Standard: Cpp11
TabWidth: '4'
UseTab: Never
```

## 4. Cấu trúc repo

- `tuan1/` … `tuan11/`: bài tập từng tuần, mỗi tuần độc lập.
- `tuan10/practice10.1/`, `tuan10/practice10.2/`: bài practice danh sách liên kết.
- `tuan11/`: `stack_array.cpp`, `stack_linkedlist.cpp`, `queue_array.cpp`, `queue_linkedlist.cpp`.

## 5. Kiểm tra trước khi kết thúc

1. Biên dịch với `-Wall -Wextra -pedantic`, không có warning.
2. Chạy thử các trường hợp: rỗng, `NULL`, biên, input sai, cấp phát thất bại (nếu mô phỏng được).
3. Đảm bảo code mới tuân thủ mục 2 và cấu hình clang-format ở mục 3.
