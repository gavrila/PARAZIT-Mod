
document.addEventListener("DOMContentLoaded",()=>{
  document.querySelectorAll(".e107forum-avatar img").forEach(i=>i.loading="lazy");

  // dark/light toggle
  const t=document.createElement("div");
  t.innerText="🕶";
  t.style.position="fixed";t.style.bottom="20px";t.style.right="20px";
  t.style.cursor="pointer";t.style.zIndex=9999;
  document.body.appendChild(t);
  t.onclick=()=>{
    document.body.classList.toggle("neon-light");
    localStorage.setItem("neonMode",document.body.classList.contains("neon-light"));
  };
  if(localStorage.getItem("neonMode")==="true") document.body.classList.add("neon-light");
});
