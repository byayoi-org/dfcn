R"DFHTML(<title>DFCN · 汉化性能火焰图</title>
<meta name="viewport" content="width=device-width,initial-scale=1">
<style>
*{box-sizing:border-box}
body{margin:0;background:#10151b;color:#eef3f6;font:14px/1.55 system-ui,"Microsoft YaHei",sans-serif;font-variant-numeric:tabular-nums;color-scheme:dark}
main{width:min(95%,1500px);margin:30px auto}
header,.tools,.path,.legend{display:flex;align-items:center;flex-wrap:wrap;gap:10px 16px}
header{justify-content:space-between}
h1,h2,p{margin:0}h1{font-size:23px}h2{font-size:16px}small,p,#time,.legend,th,.path span{color:#afbfcb;font-size:13px}
h1 span,#found{color:#ffc47b}
.stats,section{background:#19212b;border:1px solid #303e4c;border-radius:10px;margin:16px 0}
.stats{display:grid;grid-template-columns:repeat(auto-fit,minmax(136px,1fr));padding:14px 18px;gap:14px}
.stats b{display:block;font-size:21px;font-weight:600}
section{padding:16px}
button,select,input{font:inherit;color:inherit;background:#111821;border:1px solid #445464;padding:6px 12px;border-radius:6px;min-width:0;max-width:100%}
button,select{cursor:pointer}button:hover,select:hover{border-color:#ffc47b}
button:disabled{opacity:.45;cursor:default}
button[aria-pressed=true]{background:#ffc47b;border-color:#ffc47b;color:#191c20;font-weight:600}
#range{display:flex;gap:3px;flex-wrap:wrap}#find{flex:1;min-width:145px}
.path{margin:14px 0}.path button{font-size:13px;padding:4px 10px}
#summary{flex:1;overflow-wrap:anywhere}
details{margin:14px 0;border-block:1px solid #303e4c;padding:10px 0}
summary{cursor:pointer;color:#ffc47b}summary span{color:#d6e2ec;margin-left:12px}
details p{margin-top:6px}
#phases td:first-child,#steps td:first-child,#segments td:first-child,#overlaps td:first-child{border-left:4px solid var(--tone);padding-left:10px}
#phases td:nth-child(2),#segments td:nth-child(2),#steps td:nth-child(3),#overlaps td:nth-child(2){background:linear-gradient(to left,#34485b var(--share),transparent var(--share));padding-right:6px}
details .tools{margin-top:10px}
#refreshTotal,#budget,#sliceInfo{color:#eef3f6}
.scroll{overflow-x:auto}
.scroll table{min-width:700px}
.scroll :is(th,td):first-child{width:35%}
#refresh :is(th,td):nth-child(2){width:8%;color:inherit}
#steps td:nth-child(3){color:#ffc47b}
#steps button,#segments button,#overlaps button{white-space:normal;overflow-wrap:anywhere}
#concurrent td:first-child{overflow-wrap:anywhere}
#chart{display:block;width:100%;background:#10151b;border-radius:5px}
#chart svg{overflow:hidden;cursor:zoom-in}
#chart svg:hover rect,#chart svg:focus rect{stroke:white;stroke-width:3}
#chart text{fill:#10151b;font:12px ui-monospace,Consolas,monospace;pointer-events:none}
#detail{padding:8px 0;min-height:38px;overflow-wrap:anywhere}
#empty{text-align:center;padding:36px 0}
.legend span:before{content:"";display:inline-block;background:var(--tone);width:10px;height:10px;border-radius:2px;margin-right:5px}
table{width:100%;border-collapse:collapse;table-layout:fixed;margin-top:8px}
th,td{border-top:1px solid #303e4c;text-align:right;padding:7px 0 7px 8px}
th:first-child,td:first-child{width:55%;text-align:left;padding-left:0}
td button{display:block;text-align:left;padding:0;border:0;background:none;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
td button:hover{text-decoration:underline}td:nth-child(2){color:#ffc47b}
footer p{margin-top:6px}
@media(max-width:620px){section,.stats{padding:10px}main{margin-top:14px}button{padding:6px 8px}th:first-child,td:first-child{width:40%}td{font-size:12px}}
</style></head><body><main>
<header><h1><span>DFCN</span> · 汉化性能火焰图</h1><div id="time"></div></header>
<div class="stats" id="stats"></div>
<section>
<div class="tools">
  <div id="range" role="group" aria-label="帧范围"><button>完整时段</button><button>慢帧</button><button>最慢单帧</button></div>
  <select id="thread" aria-label="线程"></select>
  <input id="find" type="search" aria-label="查找调用栈" placeholder="查找函数或阶段">
  <span id="found"></span>
</div>
<details id="timing">
  <summary>渲染线程分段计时<span id="phaseSummary"></span></summary>
  <p id="budget"></p>
  <p id="schedule"></p>
  <p id="fallback"></p>
  <p>跟随帧范围，不受线程选择和图形缩放影响。阶段切换时直接计时，嵌套的已计时阶段单列，不重复相加。每帧未经过的阶段按 0 计入均值。</p>
  <table><thead><tr><th>阶段</th><th>帧均 ms</th><th>占帧间隔</th><th>单帧最高 ms</th></tr></thead><tbody id="phases"></tbody></table>
  <p>async_wait 含原生消息处理，不全是阻塞。预取发送与回执可分属相邻帧，限帧按 SDL_Delay 实际经过时间计。未拆分区间可含事件、同步或其他游戏工作，不等于等待。获取翻译锁包含进入作用域的开销。</p>
  <p>CPU 按相邻提交读数之差计，进程包含渲染线程和后台任务。短帧受系统计时精度影响，CPU 为零不代表线程空闲。</p>
</details>
<details id="join">
  <summary>回执与 display · 线程时间交集<span id="sliceSummary"></span></summary>
  <div class="tools">
    <select id="slicePhase" aria-label="渲染阶段"></select>
    <select id="slicePick" aria-label="选择全部或最长片段"></select>
  </div>
  <p id="sliceInfo"></p>
  <div class="scroll">
    <table><thead><tr><th>线程 · 同期阶段</th><th>重叠 ms</th><th>占所选时长</th><th>涉及片段</th><th>单片最高 ms</th></tr></thead><tbody id="overlaps"></tbody></table>
  </div>
  <p>按计时边界求交集，不用采样次数推算。帧号从本时段第一个有效间隔起算；同一帧可有多次回执，单列子阶段会切分片段。可单选最长的 20 段。</p>
  <p>仅含已完成的计时工作。不同线程可同时运行，占比不能相加。重叠不等于阻塞，公告队列是后台工作。短片段的渲染 CPU 受系统计时精度影响。</p>
</details>
<details id="production">
  <summary>模拟、画面生成与公告任务<span id="producerSummary"></span></summary>
  <div class="scroll">
    <table><thead><tr><th>线程 · 阶段</th><th>帧均重叠 ms</th><th>最长重叠 ms</th><th>完整片段</th><th>整段墙钟 ms</th><th>整段 CPU ms</th></tr></thead><tbody id="segments"></tbody></table>
  </div>
  <p>只统计已结束的计时片段。同一线程进入单列子阶段时切断父片段，返回后重新计时。重叠只取与所选帧相交的部分；最长指单个片段，帧均以所选全部帧为分母。后两列只累计完全落入范围的片段，不按比例拆分 CPU。</p>
  <p>逻辑步包含界面操作，不等于世界模拟耗时。插件与父视图链按是否已从原版视图返回区分，不代表特定插件。公告按出队时优先级统计执行时间，不含排队。各线程可以并行，不能与渲染计时相加。点击阶段名查找对应样本。</p>
</details>
<details id="refresh">
  <summary>DFHack 绘制链维护<span id="refreshSummary"></span></summary>
  <p>按帧范围列出进入完整维护流程或耗时 ≥ 1 ms 的刷新，只计本时段结束前已完成且与有效帧重叠的调用。跨帧显示完整调用，不与渲染线程耗时相加。</p>
  <div id="refreshBody">
    <div class="tools"><label for="refreshCall">按墙钟耗时排序</label><select id="refreshCall"></select></div>
    <p id="refreshInfo"></p>
    <p id="refreshTotal"></p>
    <div class="scroll">
      <table><thead><tr><th>阶段 · 按独占墙钟排序</th><th>次数</th><th>墙钟 ms</th><th>线程 CPU ms</th><th>差额 ms</th><th>单次最长 ms</th></tr></thead><tbody id="steps"></tbody></table>
    </div>
    <p>每个阶段扣除已单列的子阶段，单次最长指独占墙钟时间。点击阶段名可在对应线程中查找，短调用可能未采到。</p>
    <p>差额 = 墙钟 − 执行线程 CPU。等待、调度和计时精度都能影响差额，短阶段甚至可出现负值。不能把差额直接当作等待时间。— 表示 CPU 计时不可用。</p>
  </div>
</details>
<div class="path"><button id="back">← 上一级</button><button id="reset">回到根部</button><span id="summary"></span></div>
<svg id="chart" role="group" aria-label="调用栈火焰图"></svg>
<p id="empty" hidden>当前线程和帧范围没有样本。</p>
<div id="detail"></div>
<div class="legend">
  <span style="--tone:#b8cbd6">共用入口</span><span style="--tone:#f9a260">汉化作用域</span>
  <span style="--tone:#85bef5">原版 / SDL 调用</span><span style="--tone:#59d2de">DFHack / 插件调用</span>
  <span style="--tone:#c5a2fc">获取翻译锁 / 绘制链锁</span><span style="--tone:#95a4b6">未覆盖</span>
  <span style="--tone:#6fe3bd">查找命中</span>
</div>
</section>
<section id="parallel" hidden>
<div class="tools"><h2>同期线程活动</h2><select id="context" aria-label="渲染线程所处阶段"></select></div>
<p id="parallelHint"></p>
<table><thead><tr><th>其他线程 · 最内层作用域</th><th>同时出现</th><th>占该阶段样本</th></tr></thead><tbody id="concurrent"></tbody></table>
</section>
<section>
<h2>热点 · 按自身样本排序</h2>
<p>点击名称查找。自身只计最内层，包含计入下层，同名递归每个样本只计一次。百分比以当前视图为准。</p>
<table><thead><tr><th>函数或阶段</th><th>自身</th><th>包含</th><th>自身样本</th></tr></thead><tbody id="hot"></tbody></table>
</section>
<footer>
<p>从下向上读调用栈。宽度表示墙钟采样次数，不是时间线或 CPU 独占耗时。慢帧视图按相邻 Present 的间隔筛选，不能单凭间隔认定是汉化导致卡顿。</p>
<p>图中只呈现已标记的作用域。共用入口包含原版及汉化工作，原版和插件也可能回调汉化代码。顶部 CPU 按完整时段统计，100% 相当于占用一个逻辑核心，不代表 GPU 耗时。</p>
</footer>
</main>
<script>
(() => {
  const $ = id => document.getElementById(id), p = profile;
  const thread = $('thread'), chart = $('chart'), find = $('find'), range = $('range').children;
  const fmt = n => n.toLocaleString('zh-CN', {maximumFractionDigits:2});
  const ms = n => n > 0 && n < .001 ? '<0.001' : n.toFixed(3);
  $('time').textContent = p.time+' 结束 · '+fmt(p.seconds)+' 秒 · 目标间隔 '+fmt(p.interval)+' ms · 跳过采样 '+p.missed+' · 丢失帧边界 '+p.lost+' · 作用域溢出 '+p.overflow;
  for (const [label,value] of [
    ['完整帧',fmt(p.frames)], ['慢帧 ≥ '+fmt(p.threshold)+' ms',fmt(p.slow)],
    ['帧间隔 P95',p.frames ? fmt(p.p95)+' ms' : '—'], ['最长帧间隔',p.frames ? fmt(p.max)+' ms' : '—'],
    ['进程 CPU',p.cpu < 0 ? '—' : fmt(p.cpu)+'%'],
    ['渲染线程 CPU',p.renderCpu < 0 ? '—' : fmt(p.renderCpu)+'%']
  ]) {
    const item = document.createElement('div');
    item.append(document.createElement('small'),document.createElement('b'));
    item.firstChild.textContent = label;
    item.lastChild.textContent = value;
    $('stats').append(item);
  }
  const threadName = id => (String(id) === String(p.render) ? '渲染线程 ' : '线程 ')+id;
  thread.add(new Option('全部线程',''));
  for (const id of new Set([String(p.render),...p.stacks.map(row => String(row[0])),...p.refresh.map(r => String(r.thread)),...p.producer.map(r => String(r[0]))])) {
    thread.add(new Option(threadName(id),id));
    if (id === String(p.render) && id !== '0') thread.value = id;
  }
  let column = 1, root, focus;
  const node = (name,parent) => ({name,parent,total:0,self:0,children:new Map()});
  function locate(id,name) {
    thread.value = String(id);
    find.value = name;
    rebuild();
    find.focus();
  }
  function refreshTiming() {
    const calls = p.refresh.filter(r => r.overlap[column-1] > 0)
      .sort((a,b) => b.ms-a.ms);
    const select = $('refreshCall');
    select.replaceChildren();
    $('refreshBody').hidden = !calls.length;
    const dropped = p.refreshDropped ? ' · 完整时段丢弃 '+fmt(p.refreshDropped)+' 条' : '';
    if (!calls.length) {
      $('refreshSummary').textContent = '当前范围无符合条件的记录'+dropped;
      return;
    }
    for (const [i,r] of calls.entries())
      select.add(new Option((i+1)+'. '+ms(r.ms)+' ms · '+threadName(r.thread)+' · '+r.entry+(r.cross?' · 跨帧':''),i));
    const cpuTime = cpu => cpu < 0 ? '—' : ms(cpu);
    const delta = (wall,cpu) => cpu < 0 ? '—' : ms(wall-cpu);
    function showCall() {
      const r = calls[select.selectedIndex];
      const info = [threadName(r.thread),r.entry,r.completed ? '成功' : '刷新失败','触发：'+r.reason,
        r.cross ? '跨帧，与所选帧重叠 '+ms(r.overlap[column-1])+' ms' : '单帧内'];
      if (r.links >= 0) info.push('注册表活动项 '+fmt(r.links));
      if (r.hosts >= 0) info.push('去重宿主 '+fmt(r.hosts));
      $('refreshInfo').textContent = info.join(' · ');
      $('refreshTotal').textContent = '整次调用：墙钟 '+ms(r.ms)+' ms　线程 CPU '+cpuTime(r.cpu)+' ms　差额 '+delta(r.ms,r.cpu)+' ms';
      const stages = [...r.steps].sort((a,b) => b[2]-a[2]);
      $('refreshSummary').textContent = fmt(calls.length)+' 次 · 选中 '+ms(r.ms)+' ms'+
        (r.cross ? '（跨帧，重叠 '+ms(r.overlap[column-1])+' ms）' : '')+
        (stages.length ? ' · '+stages[0][0]+' '+ms(stages[0][2])+' ms' : '')+dropped;
      $('steps').replaceChildren();
      for (const [name,count,wall,cpu,peak] of stages) {
        const row = $('steps').insertRow(), button = document.createElement('button');
        row.style.setProperty('--tone',tone(name));
        row.style.setProperty('--share',Math.min(100,100*wall/(r.ms || 1))+'%');
        button.textContent = name;
        button.onclick = () => locate(r.thread,name);
        row.insertCell().append(button);
        for (const value of [fmt(count),ms(wall),cpuTime(cpu),delta(wall,cpu),ms(peak)]) row.insertCell().textContent = value;
      }
    }
    select.onchange = showCall;
    showCall();
  }
  function droppedSegments() {
    return (p.producerDropped ? ' · 生产丢弃 '+fmt(p.producerDropped)+' 段' : '')+
      (p.jobsDropped ? ' · 公告丢弃 '+fmt(p.jobsDropped)+' 段' : '');
  }
  function intersections() {
    const phase = $('slicePhase'), pick = $('slicePick'), previous = phase.value;
    const groups = new Map();
    for (const r of p.slices) {
      if (column!==1 && !r[column]) continue;
      if (!groups.has(r[0])) groups.set(r[0],[]);
      groups.get(r[0]).push(r);
    }
    $('join').hidden = !groups.size && !p.slicesDropped;
    const lost = (p.slicesDropped ? ' · 全时段丢弃渲染片段 '+fmt(p.slicesDropped) : '')+droppedSegments();
    phase.replaceChildren();
    if (!groups.size) {
      $('sliceSummary').textContent = '当前范围无片段'+lost;
      pick.replaceChildren();
      $('overlaps').replaceChildren();
      $('sliceInfo').textContent = '';
      return;
    }
    for (const id of [...groups.keys()].sort((a,b)=>p.phases[b][column]-p.phases[a][column]))
      phase.add(new Option(p.phases[id][0],id));
    if (previous!=='' && groups.has(+previous)) phase.value = previous;
    function selectPhase(keep) {
      const rows = groups.get(+phase.value).sort((a,b)=>b[5]-a[5]);
      const selected = keep ? pick.value : '';
      pick.replaceChildren(new Option('全部 '+fmt(rows.length)+' 个片段',''));
      for (const r of rows.slice(0,20)) {
        const key = r[1]+':'+r[4];
        pick.add(new Option(ms(r[5])+' ms · 第 '+r[1]+' 帧 · 起点 +'+ms(r[4])+' ms',key));
        if (key===selected) pick.value = key;
      }
      function show() {
        const chosen = pick.selectedIndex>0 ? [rows[pick.selectedIndex-1]] : rows;
        const totals = new Map();
        let wall = 0, cpu = 0;
        for (const r of chosen) {
          wall += r[5];
          cpu = cpu<0 || r[6]<0 ? -1 : cpu+r[6];
          for (let i=7;i<r.length;++i) {
            const [id,n] = r[i], v = totals.get(id) || {sum:0,count:0,peak:0};
            v.sum += n; v.count++; v.peak = Math.max(v.peak,n);
            totals.set(id,v);
          }
        }
        $('sliceSummary').textContent = p.phases[+phase.value][0]+' · '+ms(wall)+' ms'+lost;
        $('sliceInfo').textContent = '所选片段：墙钟 '+ms(wall)+' ms · 渲染 CPU '+(cpu<0?'—':ms(cpu)+' ms')+
          ' · 最长 '+ms(chosen[0][5])+' ms'+(totals.size?'':' · 无同期已完成记录');
        $('overlaps').replaceChildren();
        for (const [index,v] of [...totals].sort((a,b)=>b[1].sum-a[1].sum)) {
          const [id,name] = p.producer[index], share = 100*v.sum/wall;
          const row = $('overlaps').insertRow(), button = document.createElement('button');
          row.style.setProperty('--tone',tone(name));
          row.style.setProperty('--share',Math.min(100,share)+'%');
          button.textContent = threadName(id)+' · '+name;
          button.onclick = () => locate(id,name);
          row.insertCell().append(button);
          for (const value of [ms(v.sum),fmt(share)+'%',fmt(v.count),ms(v.peak)]) row.insertCell().textContent = value;
        }
      }
      pick.onchange = show;
      show();
    }
    phase.onchange = () => selectPhase(false);
    selectPhase(phase.value===previous);
  }
  function production(frames) {
    const rows = p.producer.map(r => [r[0],r[1],...r[column+1]])
      .filter(r => r[2]>0).sort((a,b) => b[2]-a[2]);
    const dropped = droppedSegments();
    $('segments').replaceChildren();
    $('producerSummary').textContent = (rows.length
      ? rows[0][1]+' · 帧均重叠 '+ms(rows[0][2]/frames)+' ms' : '当前范围无已完成片段')+dropped;
    $('production').querySelector('.scroll').hidden = !rows.length;
    for (const [id,name,overlap,peak,complete,wall,cpu] of rows) {
      const row = $('segments').insertRow(), button = document.createElement('button');
      row.style.setProperty('--tone',tone(name));
      row.style.setProperty('--share',100*overlap/rows[0][2]+'%');
      button.textContent = threadName(id)+' · '+name;
      button.onclick = () => locate(id,name);
      row.insertCell().append(button);
      for (const value of [ms(overlap/frames),ms(peak),fmt(complete),complete ? ms(wall) : '—',
          complete && cpu>=0 ? ms(cpu) : '—']) row.insertCell().textContent = value;
    }
  }
  function parallel() {
    const select = $('context'), previous = select.value;
    const contexts = p.contexts.filter(row => row[column]).sort((a,b) => b[column]-a[column]);
    select.replaceChildren();
    $('parallel').hidden = !contexts.length;
    if (!contexts.length) return;
    for (const r of contexts) select.add(new Option(p.names[r[0]]+' · '+fmt(r[column])+' 个样本',r[0]));
    if (contexts.some(r => String(r[0])===previous)) select.value = previous;
    function show() {
      const context = contexts[select.selectedIndex], count = context[column];
      const peers = p.concurrent.filter(r => r[5]===context[0] && r[column]).sort((a,b) => b[column]-a[column]);
      $('concurrent').replaceChildren();
      $('parallelHint').textContent = peers.length
        ? '按同轮采样次数列出前 8 项。各线程可以并行，占比不能相加，不能据此认定渲染线程在等它们。'
        : '未同时采到其他已标记的作用域。这不表示其他线程空闲。';
      for (const entry of peers.slice(0,8)) {
        const row = $('concurrent').insertRow(), name = p.names[entry[4]];
        const button = document.createElement('button');
        button.textContent = button.title = threadName(entry[0])+' · '+name;
        button.onclick = () => locate(entry[0],name);
        row.insertCell().append(button);
        row.insertCell().textContent = fmt(entry[column]);
        row.insertCell().textContent = fmt(100*entry[column]/count)+'%';
      }
    }
    select.onchange = show;
    show();
  }
  function timing() {
    const frames = column === 1 ? p.frames : column === 2 ? p.slow : 1;
    const total = p.phases.reduce((sum,row) => sum + row[column],0);
    $('phases').replaceChildren();
    $('timing').hidden = !frames || !total;
    if (frames && total) {
      const highlights = [fmt(frames)+' 帧 · 帧均 '+fmt(total/frames)+' ms'];
      const [proc,render,dispatch,request,prefetch,reuse,sync,isolated,calls,requested,...fallback] = p.budgets[column-1];
      const meanCpu = cpu => cpu<0 ? '—' : ms(cpu/frames)+' ms';
      $('budget').textContent = '帧均 CPU：渲染线程 '+meanCpu(render)+'　进程 '+meanCpu(proc);
      $('schedule').textContent = dispatch || request || prefetch || reuse || sync || isolated || calls
        ? '调度累计：分派 '+dispatch+' · 常规请求 '+request+' · 提前请求 '+prefetch+' · 取用预取 '+reuse+
          ' · 同步绘制 '+sync+' · 独立画面绘制 '+isolated+' · 限帧 '+calls+' 次（请求 '+fmt(requested)+' ms）'
        : '当前范围未观测到调度入口；未单列的等待或限帧仍可能在未拆分区间内。';
      const reasons = ['重建中','待处理输入或事件','管线前提不满足','无匹配页面提示','插件隔离条件不满足',
        '渲染器或画面槽不可用','回执无新画面','时钟或画面未同步','未到准备节拍','获取或绑定失败'];
      $('fallback').textContent = sync ? '同步绘制首个原因：'+fallback.map((n,i)=>[n,reasons[i]])
        .filter(([n])=>n).sort((a,b)=>b[0]-a[0]).map(([n,label])=>label+' '+fmt(n)+' 次').join(' · ') : '';
      for (const entry of [...p.phases].sort((a,b) => b[column]-a[column])) {
        const name = entry[0], mean = entry[column]/frames, share = 100*entry[column]/total;
        const peak = entry[column === 3 ? 3 : column+3];
        if (!entry[column]) continue;
        const row = $('phases').insertRow();
        row.style.setProperty('--tone',tone(name));
        row.style.setProperty('--share',Math.min(100,share)+'%');
        for (const value of [name,ms(mean),fmt(share)+'%',ms(peak)]) row.insertCell().textContent = value;
        if (highlights.length===1) highlights.push(name+' '+ms(mean)+' ms');
      }
      $('phaseSummary').textContent = highlights.join('　');
    }

    intersections();
    production(frames);
    parallel();
  }
  function rebuild() {
    root = focus = node(thread.selectedOptions[0].text,null);
    for (const row of p.stacks) {
      const id = String(row[0]), count = row[column];
      if (!count || (thread.value && id !== thread.value)) continue;
      let n = root;
      n.total += count;
      const descend = name => {
        if (!n.children.has(name)) n.children.set(name,node(name,n));
        n = n.children.get(name);
        n.total += count;
      };
      if (!thread.value) descend(threadName(id));
      for (let i=4; i<row.length; ++i) descend(p.names[row[i]]);
      n.self += count;
    }
    for (let i=0; i<range.length; ++i) range[i].setAttribute('aria-pressed',i+1===column);
    timing();
    draw();
  }
  function tone(name) {
    if (name.startsWith('共用')) return '#b8cbd6';
    if (/^(未覆盖|首次 display|display 返回)/.test(name)) return '#95a4b6';
    if (/^(等待|获取)(翻译锁|绘制链锁)/.test(name)) return '#c5a2fc';
    if (name.startsWith('DFHack · ')) return '#59d2de';
    if (/^(原版|SDL_)/.test(name)) return '#85bef5';
    let hash = 0;
    for (const ch of name) hash = (hash*31+ch.charCodeAt(0)) >>> 0;
    return 'hsl('+(12+hash%31)+' 88% 69%)';
  }
  function svg(parent,tag,attrs) {
    const el = document.createElementNS(chart.namespaceURI,tag);
    for (const [key,value] of Object.entries(attrs)) el.setAttribute(key,value);
    parent.append(el);
    return el;
  }
  function draw() {
    const width = chart.clientWidth, query = find.value.trim().toLowerCase();
    const pct = value => fmt(100*value/(focus.total || 1))+'%';
    const hint = () => $('detail').textContent = focus.total ? '宽度含所有下层调用；自身只计最内层样本。悬停查看明细，点击放大，Esc 返回上一级。' : '';
    $('back').disabled = $('reset').disabled = focus === root;
    $('summary').textContent = focus.name+' · '+fmt(focus.total)+' / '+fmt(root.total)+' 个样本';
    $('empty').hidden = !!focus.total;
    chart.replaceChildren();
    hint();
    const bars = [], stats = new Map(), path = new Set();
    let matched = 0, height = 0;
    function visit(n,x,depth,covered) {
      const w = width*n.total/focus.total;
      const scope = n !== root && (thread.value || n.parent !== root);
      const hit = scope && query && n.name.toLowerCase().includes(query);
      if (hit && !covered) matched += n.total;
      const first = scope && !path.has(n.name);
      if (scope) {
        if (!stats.has(n.name)) stats.set(n.name,{name:n.name,total:0,self:0,hit});
        const stat = stats.get(n.name);
        stat.self += n.self;
        if (first) { stat.total += n.total; path.add(n.name); }
      }
      if (w >= 0.5) {
        height = Math.max(height,depth+1);
        bars.push({n,x,w,depth,hit});
      }
      for (const child of [...n.children.values()].sort((a,b) => b.total-a.total)) {
        visit(child,x,depth+1,covered || hit);
        x += width*child.total/focus.total;
      }
      if (first) path.delete(n.name);
    }
    if (focus.total) visit(focus,0,0,false);
    $('found').textContent = query ? '命中 '+pct(matched) : '';
    chart.setAttribute('height',height*24);
    for (const {n,x,w,depth,hit} of bars) {
      const info = n.name+' · 包含 '+fmt(n.total)+' ('+pct(n.total)+') · 自身 '+fmt(n.self)+' ('+pct(n.self)+')';
      const bar = svg(chart,'svg',{x,y:(height-1-depth)*24,width:w,height:23,role:'button',tabindex:0,'aria-label':info});
      const group = n === root || (!thread.value && n.parent === root);
      svg(bar,'rect',{width:Math.max(0.5,w-1),height:23,rx:2,fill:hit?'#6fe3bd':group?'#b8cbd6':tone(n.name)});
      if (w >= 28) svg(bar,'text',{x:5,y:16}).textContent = n.name+'  '+
        (!group && n.children.size ? '含 '+pct(n.total)+' · 自身 '+pct(n.self) : pct(n.total));
      bar.onmouseenter = bar.onfocus = () => $('detail').textContent = info;
      bar.onmouseleave = bar.onblur = hint;
      bar.onclick = () => { focus = n; draw(); };
      bar.onkeydown = e => { if (e.key === 'Enter' || e.key === ' ') { e.preventDefault(); bar.onclick(); } };
    }
    $('hot').replaceChildren();
    const ranked = [...stats.values()].filter(s => !query || s.hit).sort((a,b) => b.self-a.self || b.total-a.total);
    for (const s of ranked.slice(0,12)) {
      const row = $('hot').insertRow(), button = document.createElement('button');
      button.textContent = button.title = s.name;
      button.onclick = () => { find.value = s.name; draw(); find.focus(); };
      row.insertCell().append(button);
      for (const value of [pct(s.self),pct(s.total),fmt(s.self)]) row.insertCell().textContent = value;
    }
  }
  thread.onchange = rebuild;
  [...range].forEach((button,i) => button.onclick = () => { column = i+1; refreshTiming(); rebuild(); });
  find.oninput = draw;
  $('back').onclick = () => { if (focus.parent) { focus = focus.parent; draw(); } };
  $('reset').onclick = () => { focus = root; draw(); };
  document.onkeydown = e => { if (e.key === 'Escape' && e.target !== find) $('back').click(); };
  window.onresize = draw;
  refreshTiming();
  rebuild();
})();
</script>
</body></html>)DFHTML"
