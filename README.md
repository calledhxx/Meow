# Meow
Meow Meow Meow Meow Meow

~~我注意到CLion的MD Viewer會把`Meow`當作執行入口~~。

## Overview
Meow是個只准你
「ㄇㄧㄠ」(`Meow`) 
「ㄏㄟㄙ」(`Hiss`)
「ㄧㄠㄨ」(`Yowl`) 
「ㄅㄨ」(`Purr`) 
的小小玩具語言。 

本語言的Process VM借鑒了x86組語及其設計，有
`AX`(A共reg)
`BX`(B共reg)
`CX`(C共reg)
`DX`(D共reg)
`CO`(Current offset reg)
`SI`(Section index reg，不是offset喔)
`SO`(Stack offset reg)
`SBO`(Stack base offset)。

(
其實阿專門設計`SI`的Index而不是Offset，
除了為了避免有命名上的衝突外，
另外一點就是不希望有人動Offset系列的Reg加上
~~不想全封死Write~~
)

## Meow 要怎麼寫
前面有提及Meow只允許你`Meow`、`Hiss`、`Yowl`、`Purr`的語言。

因此要寫出正規的Meow，就只能用這四個字喔。

先來說明每個字的功能：

### `Meow` 喵喵
`Meow`是Meow的數值資源，每次出現都會被自動push進VM Stack裡。

其寫法不單單可以是`Meow`，也可以為`Meo`、`Meowwww`...等等等。

規則很簡單的啦：

`Me` + `o`或`w`。

並且 「`Me` + `o`或`w`」最多只能有34個字，`Me`占2個、`o`或`w`占32個。

其代表的數值可以透過以下方法還原：
1. 把`Me`變成`0b`
2. 倒著排序`o`與`w`
3. 把`o`變成`1`、`w`變成`0`

結果就會是：
`0b` + `1`或`0`。

例如`Meow`：
1. 變成`0bow`
2. 變成`0bwo`
3. 變成`0b01`

簡化後變成了`0b1`也就是`1`。

根據這規則`Meow`會等同於`Meo`也會等同於`Meowwwwwwwwww`。

### `Hiss` 哈斯
`Hiss`是來搞破壞的，他會重新分配VM的Stack，並設置新的SO與SBO。

千萬不要用他喔。
### `Yowl` 邀喔
`Yowl`代表貓貓要開始動作了。

它會先從Stack讀取一個數值資源，如果讀到的是存在的「喵喵指令碼」，
那麼就會依照指令要求，再取更多數值資源，又會是推資源上去，並做相關的操作。

「喵喵指令碼」請參見 [這裡](#喵喵指令碼)

### `Purr` 呱呱
`Purr`代表一個程式段落的開始。

它跟`Meow`一樣，可以拉長長度喔，最多可以到1026個字元那麼長(1024個`r`與`Me`)。
後方有多少個`r`代表這個段落的`id`為多少。

規則是：

`Pu` + `r`

其中`r`最多可以有1024個(誰會拉那麼長？)。

### 結合
首先的首先，要先記清楚，每個不同的字要使用空格、Tab或換行分隔開！

那我們就開始摟。

第一，每個Meow代碼都要有一個程式段落，而且該程式段落的`id`要是`1`也就是說，
要有`Pur`阿。

```
Purr
```

接著呢，我們要開始繼續下個字。

通常的通常，我們會接`Meow`系列的字，也就是數值與喵喵指令碼。

```
Pur
Meo
```

當我們確認有`Meow`系列的字後，我們就可以使用`Yowl`嘞。

但但，我們之前提到`Yowl`是有可能多提資源的，所以要先對指令碼表，
確認它最多會拿多少，再去使用喔。

以目前的程式碼為例，它不會拿其他的資源，所以就可以安心使用。

```
Pur
Meo
Yowl
```

這樣就寫完了簡單的Meow程式碼了喔。

## 喵喵指令碼

|指令名稱|指令數值|最簡`Meow`|貪婪多少個其餘資源|功能|
|:-:|:-|:-:|:-:|:-:|
|Meow_PRINT|0|`Mew`|保證BO>SO的前提下一直吃，直到遇到`0`|依次打印字元|
|Meow_REVERSE_SCAN|1|`Meo`|0|獲取使用者輸入的字串，並反著推進Stack|
|Meow_WRITE|2|`Mewo`|2|將arg2的值寫入進arg1代號的Reg裡。|
|Meow_CALCULATE|3|`Meoo`|3|計算，arg1: 1:+ 2:- 3:* 4:/ 5:> 6:< 7:>= 8:<= 9:== arg2: 第一操作數 arg3: 第二操作數|
|Meow_JUMP|4|`Mewwo`|1|跳轉到arg1指定段落`id`，系統會自動分配SI、CO、SBO，並依序把原本的SI、CO、SBO推至Stack|
|Meow_RETURN|5|`Meowo`|3|回到原本的段落，依序吃SBO、CO、SI並賦予。|
|Meow_IF|6|`Mewoo`|3|若arg3為非0，則跳到以arg2為id的段落，否則跳到以arg1為id的段落。若arg3為0，那麼為0時則跳過。 跳轉會自動分配SI、CO、SBO，並依序把原本的SI、CO、SBO推至Stack|
|Meow_READ|7|`Meooo`|1|推arg1代號的Reg的值至Stack。|

## Stack 與 Register
Stack初始為1048576個`unsigned int`，全數為0。

Register初始都為0。

Register代號：

|代號|寄存器|
|:-:|:-:|
|1|AX|
|2|BX|
|3|CX|
|4|DX|
|5|CO|
|6|SI|
|7|SO|
|8|SBO|

## Runtime Error對照表

### Runtime Error

|錯誤名稱|代號|解決方法|
|:-:|:-:|:-:|
|RtErr_STACK_OVERFLOW|1|檢查堆疊情況|
|RtErr_STACK_UNDERFLOW|2|檢查堆疊情況|
|RtErr_FILESTREAM_ERROR|3|無|
|RtErr_UNDEFINED_MEOW|4|檢查`Yowl`執行前的Stack是否有位紀錄的喵喵指令碼|
|RtErr_UNDEFINED_REGISTER|5|檢查Reg代號是否介於1-8之間|
|RtErr_UNDEFINED_CALCULATE|6|檢查計算代號是否介於1-9之間|
|RtErr_CALCULATE_ERROR|7|檢查計算的除數是否為非0|
|RtErr_SECTION_UNDEFINED|8|檢查指定段落是否以被宣告|
|RtErr_NO_ENTRANCE|9|檢查斷落1(`Pur`)是否宣告|
|RtErr_REALLY_UNEXPECTED|10|無|
|RtErr_MEMORY_ERROR|11|無|
|RtErr_WRITE_ERROR|12|檢查待寫入的Reg數值是否合法|
|RtErr_STACK_NOT_CLEAR|13|檢查Frame堆疊是否乾淨|