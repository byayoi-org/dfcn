# 图书馆、艺术形式与作品怎样取名

截图里有三条诗歌形式、七条音乐形式和一首诗。前十行的名字属于**形式**，最后一行是**作品标题**。图书馆本身还有一个**地点名**。三者都能出现书、诗人或乐器等词，决定候选范围的字段各不相同。

| 名字属于什么 | 决定选词的输入 | 怎样拼写 | 先查哪张表 |
|---|---|---|---|
| 图书馆地点 | 建馆途径、全局馆名中心词、文明或学术领域 | 结构化词槽 | [馆名路径](library-routes.tsv) · [馆名与形式逐槽对照](slot-matrix.tsv) |
| 诗歌、音乐、舞蹈形式 | 题材、关联人物的领域或默认领域 | 结构化词槽 | [默认词条](default-words.tsv) · [实际候选词形](default-slots.tsv) · [题材](poetic-subjects.tsv) |
| 诗、乐曲、编舞等具体作品 | 作品类型、主题引用、文本模板、独立抽词 | 存成标题字符串 | [作品类型](title-kinds.tsv) · [模板](title-templates.tsv) · [题名用词](word-index.tsv) |

研究范围是本机 Steam 安装的 `D:/program/steam/steamapps/common/Dwarf Fortress/Dwarf Fortress.exe` 和同目录 `data/vanilla`。下文十六进制代码地址均为这份 Windows x64 PE 的 VA，映像基址 `0x140000000`。带 `_rva` 的列需加基址。反编译使用 Ghidra，分支以指令、跳表和实参为准。字段名来自项目中的 [df-structures](../../upstream/df-structures/df.language.xml)。本次只读取磁盘上的程序、原版数据和已有传说导出，未操作游戏。

## 1. 先读截图

知识列表的[原生分派](../character-knowledge-53.17/pe-reference-knowledge-list.c)位于 `0x1401704cf` 起的代码块。列表类别 14、15、16 分别按 ID 查找诗歌、音乐、舞蹈形式，再把对象 `+0x08` 的 `language_name` 交给[英语格式化函数](../character-knowledge-53.17/pe-reference-generated-form-name.c) `0x140aae180`。列表类别 17 查找 `written_content`，直接复制 `+0x08` 的标题字符串，空串显示 Untitled。随后再按作品类型显示小标题，7 对应 Poem。列表类别、名称类型、作品类型及领域编号分属不同枚举。

下表按中文画面反推。候选符合相应英文槽位或模板，**没有取到截图对应的原始记录**。中文会合并单复数，也可能把同一拼写译成不同词义。更多备选与限制见[逐行拆解](screenshot.tsv)。

| 画面文字 | 可能的英文 | 可以从结构判断什么 |
|---|---|---|
| 诗人之球体 | The Orb of Poets | POET 只能用复数 poets 作 of 补语，中心通常只能取单数 orb。 |
| 缕之风格 | The Style of Wisps | WISP 作补语只能取 wisps，中心同理取 style。 |
| 统治者之开膛者 | The Eviscerator of Rulers | EVISCERATE 和 RULER 分属 VIOLENT、LEADER。单个 WAR 领域即可同时提供两词。 |
| 藏红花黄的论铃铛 | The Saffron Bell 或 The Saffron Bells | SAFFRON 与 BELL 合法。「论」的来源未解，英文只解释了颜色与铃。 |
| 闪耀之游戏 | The Play of Sparkles 或 The Play of Sparkling | 默认音乐池中的 play 来自 PLAY PERFORM，可能被按游戏义翻译。 |
| 独眼巨人的奢侈 | The Cyclopean Luxury 或 The Cyclopean Luxuries | CYCLOPEAN 只有形容词，原名不需要所有格或人物引用。 |
| 浅表烧焦争斗 | The Singed Combat 或 The Singed Strife | SINGE 和这两个中心均可经 VIOLENT 入池。普通 MUSIC 池不能提供这一组合。 |
| 芬香的惊叹 | The Fragrant Wonder | FRAGRANCE 与 WONDER_NOUN 均在 FLOWERY。 |
| 丝的薰香 | The Silken Incense 或 The Silky Incense | SILK 与 SILKY 有两个独立形容词，incenses 也可作中心。 |
| 主红雀草原 | The Cardinal Meadow 或 The Cardinal Prairie | 默认音乐池有 meadow。prairie 要另有自然相关来源。cardinal 在这个词槽来自 CARDINAL_COLOR，指颜色。 |
| 皱缩魔法与婴儿 | The Shriveled Magic and Babies | 与 BOOK_ART 第 15 行吻合。若无主题引用，最后的 [NAME] 也会成为一次独立的名词抽取。 |

**译文线索。** 项目[知识列表](../../../src/character_knowledge.inc#L212)对非学科题名调用 [translate_creative_title](../../../src/dfcn.cpp#L16469)，按整句、书名、文化名称和通用名称等路径解释屏幕字符串。[通用词表](../../runtime/procedural-terms.tsv)中的 cyclopean、singed 分别对应「独眼巨人的」「浅表烧焦」。[本地覆盖](../../runtime/local-overrides.tsv#L1312)含 cardinal 的鸟名义，而[按词条和词性取义的表](../../runtime/procedural-word-senses.tsv#L3163)中 CARDINAL_COLOR 是「鲜红」。这些资料能解释歧义，无法证明截图当时命中了哪条汉化规则。本文未改动这些译法。

## 2. 图书馆地点名

[Wiki 建馆说明](https://dwarffortresswiki.org/index.php/Library#Setting_up_a_library)记载了新建时随机取名。[当前映像的建馆指令](pe/library-entry.asm)揭示了中心和修饰语来自不同选词器。

- **要塞里新建**。菜单处理在 `0x140338f4d` 调用 `0x1409aa010(文明, 地点+0xb8, 43)`。找不到文明时跳过这里的命名。类型 43 进 `0x1409aa189`，`R9` 是全局表 `0x142513fb8`，第五参数是文明 raw 的 `+0x3d0`，即 MAIN。原版矮人 MAIN 继承 REMAINING 的 ARTIFICE、EARTH，再剔除 DOMESTIC、SUBORDINATE、EVIL、FLOWERY、NEGATIVE、UGLY、NEGATOR。两组合并有 228 个 WORD，剔除 53 个，剩 175 个。
- **世界生成建馆**。`0x140983817` 传入 97 即 SCHOLARSHIP，映射到 THOUGHT。43 个源词仅 CLOCK、INSANITY 被排除。`0x140983920` 把 41 个词组成的临时表与同一全局中心表传给生成器。语言仍取自文明。
- **共用中心**。`0x140d49e2d` 引用 NAME_BUILDING_LIBRARY，原版 `language_SYM.txt` 第 3345–3354 行定义其九个 WORD。11 个可抽词形为 **Home、Homes、House、Houses、Library、Sanctuary、Mansion、Palace、Bastion、Vault、Treasury**。只有前两个词条允许复数中心。Library 的复数即使出现在词典中，也没有进入这个中心池。

每轮初抽以词形为单位。Home 与 Homes 合计约 2/11，Library 仅约 1/11。重抽会改变最终分布。馆藏、房间价值及书中题材没有作为这两个入口的命名参数。

| 途径 | 修饰来源 | 可用源词条 | 中心 N | 形容词 A | 连字符前项 H | 补语 Q |
|---|---|---:|---:|---:|---:|---:|
| 世界生成 | SCHOLARSHIP | 41 | 11 | 11 | 24 | 55 |
| 矮人 MOUNTAIN | ARTIFICE、EARTH | 175 | 11 | 30 | 127 | 218 |
| 精灵 FOREST | NATURE、FLOWERY | 272 | 11 | 94 | 173 | 299 |
| 人类 PLAINS | 全表再剔除 | 1,648 | 11 | 624 | 898 | 2,042 |
| 地精 EVIL | EVIL | 62 | 11 | 31 | 43 | 60 |
| 地下动物人 | 全表 | 2,196 | 11 | 849 | 1,228 | 2,658 |

文明行描述对应 raw 走普通建馆入口时的词池。能否实际建馆还取决于游戏条件。词条列在按位置展开之前计数。更多资料见已有的[馆名研究](../library-name-generation/ANALYSIS.zh-CN.md)、[中心及接受概率](../library-name-generation/library-heads.tsv)、[各文明词形](../library-name-generation/library-words.tsv)、[馆名句式](../library-name-generation/library-patterns.tsv)和 [39 条带族语名的传说记录](../library-name-generation/library-legends.tsv)。

## 3. 艺术形式的选词来源

[Wiki 的表演者条目](https://www.dwarffortresswiki.org/index.php/Performer)区分文化生成的形式和遵循这些形式创作的作品。原版 `vanilla_entities/objects/entity_default.txt` 在第 970–972、1276–1278、1702–1704、2011–2013 行为四大文明声明三类形式的生成标记。沿[创建和取名调用](pe/form-entry.asm)能追到以下位置。

| 形式 | 按文明创建的调用 | 带人物参数的调用 | 创建函数 | 最终命名调用 | 名称类型 |
|---|---|---|---|---|---:|
| 诗歌 | 0x1409eebba | 0x140bf8a55 | 0x1409e6900 | 0x1409eb541 | 44 |
| 音乐 | 0x1409eee3a | 0x140bf8715 | 0x1409dfb00 | 0x1409e6065 或 0x1409e60d2 | 45 |
| 舞蹈 | 0x1409eeffb | 0x140bf8450 | 0x1409d9410 | 0x1409df464 或 0x1409df4ce | 46 |

三者在 [0x1414e3a00](pe/form-selector.c) 建表。名称类型减去 18 后，经 `0x1414e3dd0` 字节重映射，三者都落到 `0x1414e3cb5`。第四、第五参数同时指向栈上的临时主要表。**艺术形式的中心 N 和其余修饰语从同一份领域词池取。** 它们借用文明的语言拼写族语名，未直接套用文明 MAIN 或馆名中心表。

### 诗歌形式

[题材收集代码](pe/poetic-topics.c)依次读取全诗 subject/target（形式 +0xd4/+0xd8）、每节 subject/target（节 +0x184/+0x188）和每节两组并行的逐行题材及目标向量（节 +0xf8/+0x110）。三张跳表分别从 `0x1409eb8dc`、`0x1409eb91c`、`0x1409eb95c` 开始。每张表的下标均为题材编号减 5。[题材明细](poetic-subjects.tsv)保留三个落点和单独使用该题材时的词池大小。

| 题材编号和含义 | 加入的领域 |
|---|---|
| −1 无、0–4 往事至新近退休者、6 地点、7 野外地区、18 人物性格 | 本层不增加领域，仍继续读其他层 |
| 5 宗教 | WISDOM 127 |
| 8 自然、9 恋人 | 分别为 NATURE 75、LOVE 60 |
| 10 家庭 | CHILDREN 11、FAMILY 30 |
| 11 酒饮 | DANCE 17、FESTIVALS 34、GAMES 43 |
| 12 旅程、13 战争、14 狩猎 | 分别为 TRAVELERS 113、WAR 122、HUNTING 48 |
| 15 采矿 | METALS 66、MINERALS 67 |
| 16 死亡 | DEATH 21 |
| 17 不朽 | REBIRTH 89、YOUTH 129 |
| 19 指定历史人物 | 按目标 ID 找人，读取其形而上资料中的全部 spheres |
| 20 指定概念 | 目标值不为 −1 时，直接添加该领域 |

**三层全部收集完仍为空**，才在 `0x1409eb4f1` 补入 POETRY 85。只有战争题材时，WAR 将 VIOLENT、LEADER、ASSERTIVE 放入包含组，得到 258 个 WORD。EVISCERATE 可作单数中心 eviscerator，RULER 可作复数补语 rulers。这个过程可以解释截图第三行，仍有其他领域组合能产生同样的词。

### 音乐与舞蹈形式

音乐在 `0x1409e02e3` 看用途字段 `+0x118`。仅当值为 2（Devotion），且 `+0x11c` 有有效崇拜目标时，查找该历史人物。沿人物 `+0x130` 再取首个指针，得到 [metaphysical_profilest.spheres](../../upstream/df-structures/df.history_figure.xml#L166) 所在对象。指针存在时就用该领域向量。否则在 `0x1409e607c` 组装单元素 MUSIC 74。进行曲用途本身不会直接指定 WAR。

舞蹈在 `0x1409da68c` 优先使用 `+0xe0` 的故事人物 ID。只有该 ID 为 −1、舞蹈场合 `+0x88` 为 Sacred 0，且 `+0x80` 的关联音乐形式有效时，才沿该音乐的 Devotion 目标取人物。没有得到领域对象就在 `0x1409df478` 使用 DANCE 17。这里没有直接复制伴奏音乐的名称。

音乐和舞蹈判断的是**指针**。对象存在但领域向量为空，会把空向量交给建表函数。诗歌则判断已收集的**元素数**。两种情形的后备行为不同。

## 4. 从领域得到可抽的词形

[Wiki 的 FLOWERY](https://dwarffortresswiki.org/index.php/Language_SYM.txt/Flowery)、[MUSIC](https://dwarffortresswiki.org/index.php/Language_SYM.txt/Music) 和 [THOUGHT](https://dwarffortresswiki.org/index.php/Language_SYM.txt/Thought) 页面说明了领域和词组的关系。本机 [130 项代码分派](pe/sphere-symbols.asm)给出了实际包含与排除集合。领域和原版 SYMBOL 即使同名，也处在不同层级。

1. 按领域向量逆序调用 `0x14076ca80`，由 `0x14076b790` 把领域映射为包含、排除两组 SYMBOL 名，再解析为编号。[全部领域表](spheres.tsv)给出每个领域的跳转地址、组名及词数。
2. 分别合并所有领域的包含组和排除组，去重。**同一个组同时在两边出现时，先从排除组移除它**。所以 WAR 显式包含 VIOLENT 时可以使用暴烈词。两个不同组仅仅共用某个 WORD，则仍会执行词条层的剔除。
3. [建表函数](pe/build-selector.c) `0x140d4eb70` 将包含组的 WORD 编号取并集。若这时并集为空，先用全部 WORD。接着按仍有效的排除组删除词条。空领域向量因此能用全表。不存在把多个单领域的**最终词池**直接拼起来的步骤。
4. 把保留词条交给[词形展开函数](pe/fill-slots.c)。词条出现在三个组中不会得到三倍投票。同一词条能填同一槽的两种词性，则有两个初抽位置。

通用排除组是 DOMESTIC、SUBORDINATE、NEGATIVE、UGLY、NEGATOR、EVIL、DEATH、VIOLENT。FOOD 省去 DOMESTIC，MUSIC 再排 SILENCE，SILENCE 再排 MUSIC。组合时先收集各领域各自给出的排除组，再统一消去显式包含组。

| 默认领域 | 包含组 | 合并词条 | 被剔除 | 留下 | N | A | H | Q |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| POETRY 85 | FLOWERY + THOUGHT | 162 | 23 | **139** | 144 | 72 | 76 | 146 |
| MUSIC 74 | FLOWERY + MUSIC | 136 | 29 | **107** | 109 | 59 | 56 | 110 |
| DANCE 17 | FLOWERY + DANCE | 127 | 23 | **104** | 97 | 63 | 54 | 100 |

三者共用 96 个词条，合并去重后有 152 个。只在这三个默认池中比较，诗歌独有 38 个，音乐独有 10 个，舞蹈独有 2 个。音乐独有的是 BELL、CHANT、DRUM、DRUM VERB、PHRASE、RHYME、RING_SOUND、TONE、TRUMPET、VERSE。舞蹈独有的是 DANCE、TROT。**POET、POETRY 也可出现在音乐形式里**，因为它们同时在 FLOWERY 中。

原版 `language_SYM.txt` 第 5 行开始的 FLOWERY 有 122 个词条，第 2515 行的 THOUGHT 有 43 个，第 2914 行的 DANCE 有 7 个，第 3169 行的 MUSIC 有 19 个，第 3203 行的 SILENCE 有 16 个。MUSIC 中 HORN 因 VIOLENT 被剔除，HUM 因 DOMESTIC 被剔除，DIRGE 因 DEATH 和 NEGATIVE 被剔除。DANCE 中的 HOP_NOUN 与 HOP_VERB 也会被 DOMESTIC 剔除。可在[默认词条表](default-words.tsv)直接看到原因。

## 5. 抽取、重排和拒绝规则

[Wiki 命名概览](https://www.dwarffortresswiki.org/index.php/Names_and_symbols)介绍了通用复合结构。[词形标记](https://dwarffortresswiki.org/index.php/Language_token)可与下表对读。这里的四种名称类型 43–46 都经 `0x140aac653` 跳到 `0x140aad227`。七个槽只使用后五个，槽 0、1 的前后复合词为空。不要把选词器的池编号直接当作输出下标。

| 角色 | 选词池 | 输出槽 | 词条偏移、词性偏移 | 允许的形式 |
|---|---:|---:|---|---|
| 中心 N | 2 | 5 | +0x54、+0x66 | THE_NOUN_SING / THE_NOUN_PLUR |
| A1、A2 | 3 | 2、3 | +0x48 / +0x4c、+0x60 / +0x62 | 非空 ADJ，不需要复合标记 |
| 连字符前项 H | 4 | 4 | +0x50、+0x64 | THE_COMPOUND_NOUN_SING / PLUR、THE_COMPOUND_ADJ、THE_COMPOUND_PREFIX |
| of 补语 Q | 5 | 6 | +0x58、+0x68 | OF_NOUN_SING / OF_NOUN_PLUR 或 VERB 的非空动名词形式 |

词性编号 0 为单数名词，1 为复数，2 为形容词，3 为前缀，8 为动名词。词条编号按 32 位存储，词性按 16 位存储。名称记录的语言在 +0x6c，类型在 +0x70，有名标记在 +0x72。

[生成器指令](pe/name-assembly.asm)对应以下普通分支。rand(n) 的结果从 0 到 n−1。

~~~text
重复至多 100 轮
    清空七槽，设置语言、名称类型和有名标记
    N ← 从中心表第 2 池抽一项
    mode ← rand(3)
    若 rand(50) ≠ 0，mode ← rand(2)
    若 mode 为 0 或 2，Q ← 修饰表第 5 池
    若 mode 为 1 或 2
        A1 ← 修饰表第 3 池
        若 rand(100) = 0，A2 ← 修饰表第 3 池
    若 rand(100) = 0，H ← 修饰表第 4 池
    若两个形容词都有值且 A1.dist < A2.dist，交换两者的编号与词性
    若已填槽的 WORD 互异且 N、Q 没有同时取复数名词，返回
轮次耗尽时保留末轮
~~~

- **形容词顺序**。[Wiki 的 language_words.txt 条目](https://www.dwarffortresswiki.org/index.php/Language_words.txt)写小值在前。本机指令 `0x140aaca0e` 比较两个 WORD 的 +0x140，`0x140aaca14` 在第一项大于等于第二项时跳过交换。因此按 ADJ_DIST **降序，同值保留抽取次序**。
- **重抽**。冲突按 WORD 编号判定，不能用大小写或单复数区分同一词条。N 和 Q 同为复数时也重抽整个名字。H 的复数和 Q 的动名词不触发双复数规则。某槽为空时，[选词函数](pe/pick-word.c)另有从全部 WORD 和九种词性抽取的退路。单独使用 BALANCE、GAMES、LUCK 时 H 池为空，因此也要考虑这种稀有情况。
- **随机数**。程序使用[已有随机函数反编译](../library-name-generation/pe-rng.c)中的 624 字状态、跨度 397 的 MT 递推。若 u 是其返回的无符号字，M = 2,147,483,647，对 n ≥ 2 的缩放是 `floor((u mod M) / (floor(M/n)+1))`。单元素词池直接用下标 0。取整有极小偏差。
- **显示**。英文顺序是 `The [A1] [A2] [H-]N [of Q]`。其中 A1 和 Q 至少有一个，A2 依赖 A1。族语按 [T_WORD 拼写](../library-name-generation/pe-native-format.c)，顺次合并 A1、A2、H、N 的词根，有 Q 时另空一格追加 Q。单复数共用词根。举例说，按原版矮人语词根，The Orb of Poets 得到 Vabôk Olnen。截图没有给出文明，不能据此认定其族语。

### 默认池能生成多少名字

只取 Q、只取 A、同时取两者的单轮概率约为 149/300、149/300、1/150。已有 A1 时另有约 1% 机会取 A2。H 无论哪种模式都另抽一次约 1%。三种模式共展开十种结构。

| 默认词池 | 单轮正常接受率 | The A1 N 在接受结果中 | The N of Q 在接受结果中 | 正常可用的不同英文拼写数 |
|---|---:|---:|---:|---:|
| POETRY | 91.7701% | 52.7521% | 45.1440% | 4,557,002,585 |
| MUSIC | 90.5687% | 53.3713% | 44.5371% | 1,247,570,225 |
| DANCE | 91.7728% | 52.6429% | 45.2651% | 1,149,307,274 |

[十种结构逐项数据](default-patterns.tsv)来自组合计数。对每个 WORD，一次可不使用或只填一个未占槽，记录 N、Q 是否为复数、形容词个数和距离。按抽取顺序计数时两个不同形容词有两种次序，按显示拼写计数时仅同距离保留两种次序。POETRY 的 Q 中，LEARN 的名词与动名词都写 learning，算两个抽签位置、一个显示拼写。对每个结构，将初始概率乘以有效有序组合数与全部有序组合数之比，再除以所有结构的总接受率，得到表中占比。

这些数量只描述指定默认池、原版词形和通过常规冲突筛选的英文结果。概率按各次独立等概率近似，不含第 100 轮仍冲突的极小尾项。不能将这些占比当作所有世界的实测分布，或把三个池的拼写数直接相加。

## 6. 诗、乐曲、编舞与书名

[Wiki 的 Book 条目](https://dwarffortresswiki.org/index.php/Book)介绍了两份文本集以及诗歌、歌曲标题和书名的关系。实际创建写作内容时，[调用指令](pe/title.asm) 在 `0x140c403b7` 区分有无主题引用。有引用时通过虚表 +0x88 调用主题提供者。该路径没有引用时，在 `0x140c403d3` 和 `0x140c403e7` 用同一地址 `0x14170c200` 构造两个 `[NOUN]` 字符串，作为 NAME、NO_ART_NAME 的值。

[类型分派](pe/title-select.c) `0x140efc750` 按 `written_content_type` 的编号选文本集。[类型表](title-kinds.tsv)覆盖 0–25 的所有分支。

| 本分派的结果 | 类型编号 | 原版行数 |
|---|---|---:|
| BOOK_ART | 3–8、11–14、20，包括 7 诗、12 乐曲和 13 编舞 | 18 |
| BOOK_INSTRUCTION | 0–2、10、15–19、21–25 | 155 |
| 跳过这里的模板和展开 | 9 信件 | — |

`0x141336dd0` 把选择值 0、1 对应到两份文本集，[0x141337910](pe/pick-preset.c)按文本集行数随机取下标。每行有一次机会。模板按实际行保留在[题名模板](title-templates.tsv)，另列 SECRET_DEATH 的 21 个候选主题词。后者由[互动引用分支](pe/title-alternative.c)等资料解释，不能并入普通诗题的 18 行。

### 七个占位符

[0x140efb4d0](pe/title-expand.c) 按以下顺序逐种搜索并替换。后处理的占位符可以来自前面的替换结果。这解释了为什么没有主题引用时，含 NAME 的模板仍然能产生带名词的标题。

| 次序 | 占位符 | 来源与规则 |
|---:|---|---|
| 1 | [NAME] | 主题提供者传入的完整英文，可能有冠词、专名，或再次待展开的 [NOUN]。 |
| 2 | [NO_ART_NAME] | 主题提供者传入的另一份字符串。常用[去冠词函数](pe/article.c)先看开头的 `the ` / `The `，再消去同大小写的匹配串，内部同样的冠词也可能受影响。 |
| 3 | [ANY_PRONOUN] | He、She、I、You、We、They、It 七选一。 |
| 4 | [ANY_AGE] | 从世界时代列表抽一项并格式化，列表为空时使用 the Age。 |
| 5 | [ADJ] | 从全体 WORD 抽非空形容词，最多 100 次，兜底 large。原版 849 个非空形容词。 |
| 6 | [NOUN] | 从全体 WORD 抽有名词形式的词条，最多 100 次，兜底 rock。单复数都存在时约各一半，只有一种时取可用形式。原版有 1,738 个单数、1,525 个非空复数。 |
| 7 | [PHRASE] | 独立短句生成器，见下文。 |

标题的 ADJ / NOUN 直接看有无词形，不要求 THE_NOUN、OF_NOUN 等许可，也不使用诗歌形式的 139 词默认范围。名词先抽 WORD 再决定数，因此不能把所有单复数平铺成等权表。两类插入词调用 `0x1405468a0`，末尾再调用 `0x140546b30` 处理标题开头，不会把所有内部连接词一概首字母大写。

**最后一行如何成立。** `text_book_art.txt` 第 15 行的原文是 `The [ADJ] [NOUN] and [NAME]`。在上述无引用路径上，先变成 `The [ADJ] [NOUN] and [NOUN]`。从 SHRIVEL、MAGIC、BABY 可分别得到 Shriveled、Magic、Babies。中文会丢失数的信息，亦不能排除实际 NAME 由其他引用提供。该模板的初抽机会约为 1/18，具体标题还需乘以每个位置的选择概率。

### 主题提供者与短句

从当前映像的 MSVC RTTI 提取到 69 个 general_ref 虚表绑定，43 个共用空方法，余下 26 个绑定涉及 22 个不同实现。[主题证据](title-subject-evidence.tsv)保留虚表槽、分支、字面量、片段和调用地址。[主题索引](title-subjects.tsv)按提供者及字面量分组，共 967 行，含 913 种不同的静态字符串。部分字符串是拼装材料，这个数字不能当作可产生的完整主题数。人名、地点、时代、语言、既有标题及动态引用均可能取决于世界。

形式作为**另一作品的主题**时又有一次选择。以下三种有效引用各约一半使用该形式的英文专名，另一半从对应四个泛称中选择。某个泛称约占这种引用的 1/8，模板还可能根本不打印主题。

| 引用 | 泛称的去冠词形式 | 反编译 |
|---|---|---|
| 诗歌形式 | Poetry、Poem、Verse、Words | [0x140efc880](pe/title-subject-poetry.c) |
| 音乐形式 | Voice、Rhythm、Notes、Music | [0x140efcb70](pe/title-subject-music.c) |
| 舞蹈形式 | Dance、Rhythm、Moves、Steps | [0x140efcee0](pe/title-subject-dance.c) |

[引用已有作品](pe/title-subject-written.c)时可复制作品标题并另做去冠词形式。不要仅凭作品带有 form_id 就断定它的主题引用一定指向该形式。

BOOK_ART 第 8 行只有 [PHRASE]，第 16 行是 `[NAME]: [PHRASE]`。短句由可选前缀、主语、动词、可选后缀组成。

- 前缀约 1/3 出现，从 Only、Suddenly、Surely、Then、Slowly 等权选一。
- 主语 14 选一。The Sands 和 The Wise 标为复数。另 12 项按单数处理。
- 动词 7 选一。Will Tell、Can Say 不变，Foretell、Know、Mourn、Weep、Laugh 在单数主语后加 s。
- 后缀约 1/3 出现，四项为 In The End、Afterward、In The Beginning、There。

共 `6 × 14 × 7 × 5 = 2,940` 种短句。因为前后缀各有约 2/3 的机会缺省，这些短句并非等概率。[因子表](title-factors.tsv)保留选择编号和权重，[完整短句表](title-phrases.tsv)附按项目现有措辞组合的中文和抽到 PHRASE 后的条件概率。

## 7. 现成世界里的形式与作品

[形式名索引](legends-forms.tsv)收录本机已有的两对传说导出。普通 XML 声明 CP437，提供形式描述、作品 form_id 及 title；同前缀的 legends_plus.xml 声明 UTF-8，提供形式英文专名。按**导出前缀、形式类别、形式 ID**连接，不跨世界或类别合并同号记录。表中保留描述开头、关联作品数和文件顺序中的第一件关联作品。资料包中另有 `legends-art-works.tsv`，逐条保留实际作品和所属形式。

| 导出前缀 | 诗歌形式 | 音乐形式 | 舞蹈形式 | 诗 | 乐曲 | 编舞 |
|---|---:|---:|---:|---:|---:|---:|
| region3-00100-01-01 | 461 | 441 | 425 | 6,402 | 3,651 | 325 |
| region3-00500-01-01 | 694 | 849 | 587 | 38,898 | 30,724 | 2,101 |
| 合计 | 1,155 | 1,290 | 1,012 | 45,300 | 34,375 | 2,426 |

共 3,457 条艺术形式、82,101 条艺术作品记录。以下是导出中的实际名称，和截图的反推分开使用。

| 导出 | 形式记录 | 形式名 | 描述提供的线索 | 其中一件作品 |
|---|---|---|---|---|
| 00100 | 诗歌 0 | The East Trade | 旅程 | 1295 · Nightmares and Nothing More |
| 00100 | 诗歌 31 | The Hero of Direction | 战争 | 444 · We See Complexity |
| 00100 | 音乐 4 | The Pristine Dale | 献给 Vera Jumpedsnarled 的宗教音乐 | 无关联作品 |
| 00500 | 音乐 0 | The Aquamarine Bells | 纪念重大事件 | 332 · Rancor |
| 00500 | 诗歌 160 | The Cyclopean Luxuries | 就选定题材发牢骚的轻快诗体 | 452 · Strangenesses and the Ape |
| 00500 | 舞蹈 206 | The Play of Sparkles | 社交群舞 | 无关联作品 |

这也说明为什么不能只看英文反推类别。与截图中「独眼巨人的奢侈」「闪耀之游戏」相近的拼法，在已有导出中分别用于诗歌形式和舞蹈形式。截图本身将两者标为音乐形式，仍应按画面类别解读。

## 8. 词表怎么查

所有 TSV 都是 UTF-8，首行为字段名。多值通常用竖线分隔，WORD 内的空格与下划线应原样保留。中文释义取自项目现有[词条义项](../../runtime/procedural-word-senses.tsv)、[作品主题](../../runtime/book-title-translations.tsv)和[短句措辞](../../runtime/book-title-phrases.tsv)，用于辨义。它们不保证等于当前游戏画面中的实际译文。

| 想查的内容 | 文件和读法 |
|---|---|
| 一行中文可能对应什么 | [screenshot.tsv](screenshot.tsv) 有 11 行，英文列全部是反推。 |
| 哪些词同时可用于馆名和形式 | [slot-matrix.tsv](slot-matrix.tsv) 有 7,177 个位置、词条、词性组合。按 slot 和 word 筛选，1 表示能进入对应的普通池。Library_World 指世界生成馆名，Library_MOUNTAIN 指玩家矮人建馆。 |
| 为什么某词能入选或被剔除 | [default-words.tsv](default-words.tsv) 列三组默认池的 180 个源词条。加号后是命中的包含组，减号后是导致剔除的组，空白表示未被选入。N、A、H、Q 是该词自身的资格。 |
| 默认池实际抽到哪些词形 | [default-slots.tsv](default-slots.tsv) 分三类列出 1,086 条候选，含词性编号、中文义项、许可标记、RAW 行号与四种语言词根。 |
| 从任意单字反查领域、书名和原文 | [word-index.tsv](word-index.tsv) 覆盖 2,196 个 WORD。title_* 是题名的独立词形，single_sphere_ids 只表示该领域单独使用时的成员资格。 |
| 多领域题材怎样合并 | 先查 [poetic-subjects.tsv](poetic-subjects.tsv)，再从 [spheres.tsv](spheres.tsv) 分别合并 include_symbols 和 cull_before_cancel。消去冲突组后，在 [symbol-words.tsv](symbol-words.tsv) 中展开。原版 84 个 SYMBOL 共 3,198 条成员关系。 |
| 其他作品标题 | 由 [title-kinds.tsv](title-kinds.tsv) 到 [title-templates.tsv](title-templates.tsv)，再查 [title-subjects.tsv](title-subjects.tsv)、[title-factors.tsv](title-factors.tsv) 和 [title-phrases.tsv](title-phrases.tsv)。实际主题还要看引用。 |
| 指令与反编译 | [跳转映射](pe/switches.tsv)保留枚举值、减基数后的下标、字节重映射、实际分支入口。配合 [形式入口](pe/form-entry.asm)、[领域分派](pe/sphere-symbols.asm)、[馆名入口](pe/library-entry.asm)、[词槽与重抽](pe/name-assembly.asm)、[题名入口](pe/title.asm) 阅读。 |

### 证据边界

- `pe/` 下的 C 文件是静态反编译文本，部分仅从函数中段取块，局部变量、栈参数、跳表标签会有推断误差。例如 [resolve-symbols.c](pe/resolve-symbols.c) 把首参误显示为 0，但在 `0x14076ca80–0x14076caca` 的指令中 CX 一直保留调用者的领域编号。另一个例子是 [form-selector.c](pe/form-selector.c) 末尾省略了第五参数，栈上的 `[rsp+0x20]` 在 `0x1414e3cbd` 有明确写入。
- [title-expand.c](pe/title-expand.c) 的字符串超长异常路径在 `0x140efc6d3` 调用后反编译截断。普通输出在 `0x140efc6d2` 返回，模板替换、词形和短句分支均保留对应汇编。音乐、舞蹈上游选人物的条件以 [form-entry.asm](pe/form-entry.asm) 的原始片段为准。
- 项目中的旧题名目录可作语义参考。本目录的地址与主题虚表证据来自本机实际映像。模组改写 RAW、运行时生成词、用户命名、缺词后备以及具体世界的动态引用都可能超出静态词表。未恢复截图世界的种子、人物或词槽记录，也未在游戏内观察显示结果。
