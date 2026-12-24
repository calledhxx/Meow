# Meow
## 指令說明
### `Yowl` 執行

### `Hiss` 關鍵字提示
`Hiss`後方的位元碼(`Me[ow]+`)將會解析器解析為單個或多個位元碼。

將會納入len。

例如

1. `Hiss Meow`：回傳`"Meow"`

### `Me[ow]+` 位元碼
其中，符合`Me[ow]*(w*)`的位元碼都會回傳相同的數。

不納入len。

例如：

1. Meoow (0b11)
等同於
Meoowwwww (0b11)

2. Meowoow (0b1101)
等同於
Meowoowwwww (0b1101)

## 指令說明

