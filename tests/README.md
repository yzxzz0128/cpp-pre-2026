# 测试目录说明

先编译：在仓库根目录运行 `build.bat`，生成 `cpp_pre.exe`。

然后运行：

```bat
tests\run_tests.bat
```

脚本会：

1. 编译并运行 `list_unit.cpp`（单链表删除头/中/尾、释放）和 `util_unit.cpp`（日期、中文宽度、补齐）；
2. 用 `input_*.txt` 驱动 `cpp_pre.exe`，把输出写入 `output_*.txt`；
3. 每次运行前把 `data/equipment.txt` 复制为 `tests/data_work.txt` 和 `tests/data_edge.txt`，避免测试数据被上次运行污染。

## 主要输入文件

| 文件 | 用途 |
|---|---|
| `input_basic.txt` | 查询、排序、统计、逾期、退出 |
| `input_crud.txt` | 增加、修改、删除、借出、归还、保存 |
| `input_bad.txt` | 坏行、重复编号、非法字段、BOM |
| `input_missing.txt` | 文件不存在→空表启动 |
| `input_empty.txt` | 空文件 |
| `input_savefail.txt` | 保存到不存在的目录 |
| `input_invalid_menu.txt` | 非法菜单输入 |
| `input_borrow_date.txt` | 非法借出日期与重试 |
| `input_add_invalid.txt` | 重复编号、空名称、非法价格 |
| `input_eof.txt` | 加载失败后输入结束（EOF） |
| `input_empty_ops.txt` | 空表统计/逾期/排序 |
| `input_bom.txt` | 带 UTF-8 BOM 的异常数据文件 |
| `input_query_cat.txt` | 按类别查询 |
| `input_query_borrower.txt` | 按借用人查询 |
| `input_b05.txt` | 借出日期留空使用今天 |
| `input_r04.txt` | 逾期归还提示 |

测试数据文件：

- `data_bad.txt`：8 行，含字段数错误、重复编号、非法价格、缺借用人、非法日期、在库带借用人等；
- `data_bom.txt`：`data_bad.txt` 的 UTF-8 BOM 版本；
- `data_empty.txt`：空文件；
- `data_work.txt` / `data_edge.txt`：样例数据副本（运行测试时覆盖）。
