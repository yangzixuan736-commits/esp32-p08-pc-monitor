#pragma once
const char dashboard[] PROGMEM = R"PAGE(<!doctype html>
<html lang="zh"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>电脑负载</title>
<style>
body{background:#101b21;color:#f4f7ec;font:16px system-ui;margin:9vh auto;max-width:540px;padding:24px}
h1{font-size:32px;letter-spacing:2px}p{color:#95b4bd}section{margin:46px 0}
strong{display:block;font-size:64px;font-weight:600;font-variant-numeric:tabular-nums}
progress{width:100%;height:14px;accent-color:#9de5c2}#mem{accent-color:#ffbb74}
</style><h1>电脑负载</h1><p id="state">正在连接…</p>
<section>处理器<strong id="cpuText">—</strong><progress id="cpu" max="100" value="0"></progress></section>
<section>内存<strong id="ramText">—</strong><progress id="mem" max="100" value="0"></progress></section>
<script>
const el=id=>document.getElementById(id);
async function read() {
  let data;
  try {
    const options={cache:'no-store'};
    if(window.AbortSignal && AbortSignal.timeout) options.signal=AbortSignal.timeout(3200);
    const res=await fetch('/data',options);
    data=await res.json();
    el('state').textContent=data.online?'刚刚更新':'等待电脑发送数据';
  } catch(e) {el('state').textContent='连接中断，正在重试';}
  for (const [key,bar] of [['cpu','cpu'],['ram','mem']]) {
    const ready=data && data.online;
    el(key+'Text').textContent=ready?data[key]+'%':'—';
    el(bar).value=ready?data[key]:0;
  }
  setTimeout(read,1000);
}
read();
</script></html>)PAGE";
