# TUcamera.mlapp 备份说明

这个文件夹专门存放 MATLAB App Designer 主程序的备份文件：

```text
..\TUcamera.mlapp
```

## 文件名规则

备份文件名格式如下：

```text
TUcamera.mlapp.bak_YYYYMMDD_HHMMSS
```

- `YYYYMMDD` 表示备份日期。
- `HHMMSS` 表示备份时间，使用 24 小时制。
- 文件名中的时间戳表示这个备份文件的创建时间。

## 当前已有备份

```text
TUcamera.mlapp.bak_20260722_174350
```

这个备份是在修改实验文件夹编号逻辑之前创建的。它保留的是旧版本逻辑：程序从 `ExpCounter` 开始查找，并使用第一个不存在的编号文件夹。

当前正在使用的 `..\TUcamera.mlapp` 已经改成新逻辑：同一天内创建新实验文件夹时，会扫描当天已有的数字编号文件夹，并使用：

```text
max(existing numeric folder names) + 1
```

也就是说，如果当天已有最大编号是 `142`，下一次会创建 `143`，不会回头补 `84`、`85` 这类中间空号。

## 恢复方法

恢复备份前，先关闭 MATLAB、正在运行的 App，以及所有 App Designer 窗口。然后把选定的备份文件复制到上一级目录，并重命名为：

```text
TUcamera.mlapp
```

不要直接编辑备份文件本身。
