/* ==========================================================================
   DAA Portfolio — Shared Client Utilities
   Author: Ankit Kumar (Roll No. 631 | USN: 01FE25BCS386 | 3rd Semester)
   ========================================================================== */

(function () {
  const THEME_KEY = "daa-portfolio-theme";

  function applyTheme(theme) {
    document.documentElement.setAttribute("data-theme", theme);
    const label = document.querySelector("[data-theme-label]");
    if (label) {
      label.textContent = theme === "dark" ? "Light" : "Dark";
    }
  }

  function initTheme() {
    const saved = localStorage.getItem(THEME_KEY);
    if (saved === "light" || saved === "dark") {
      applyTheme(saved);
    } else {
      const prefersDark =
        window.matchMedia &&
        window.matchMedia("(prefers-color-scheme: dark)").matches;
      applyTheme(prefersDark ? "dark" : "light");
    }

    const btn = document.querySelector("[data-theme-toggle]");
    if (btn) {
      btn.addEventListener("click", () => {
        const current =
          document.documentElement.getAttribute("data-theme") || "light";
        const next = current === "dark" ? "light" : "dark";
        localStorage.setItem(THEME_KEY, next);
        applyTheme(next);
        window.dispatchEvent(new CustomEvent("daa-theme-changed", { detail: next }));
      });
    }
  }

  function initMobileNav() {
    const toggle = document.querySelector("[data-menu-toggle]");
    const links = document.querySelector("[data-nav-links]");
    if (!toggle || !links) return;

    toggle.addEventListener("click", () => {
      const isOpen = links.classList.toggle("open");
      toggle.setAttribute("aria-expanded", String(isOpen));
    });
  }

  function initCopyButtons() {
    document.querySelectorAll("[data-copy-target]").forEach((btn) => {
      btn.addEventListener("click", async () => {
        const block = btn.closest(".code-block");
        const codeEl = block ? block.querySelector("pre") : null;
        if (!codeEl) return;

        try {
          await navigator.clipboard.writeText(codeEl.innerText);
          const original = btn.textContent;
          btn.textContent = "Copied";
          setTimeout(() => {
            btn.textContent = original;
          }, 1400);
        } catch {
          btn.textContent = "Failed";
        }
      });
    });
  }

  function initScrollEnhancements() {
    const railLinks = Array.from(document.querySelectorAll(".rail-list a[href^='#']"));
    const targets = railLinks
      .map((a) => document.querySelector(a.getAttribute("href")))
      .filter(Boolean);

    const progress = document.createElement("div");
    progress.className = "read-progress";
    document.body.prepend(progress);

    const topBtn = document.createElement("button");
    topBtn.type = "button";
    topBtn.className = "back-top";
    topBtn.setAttribute("aria-label", "Back to top");
    topBtn.textContent = "Top ↑";
    topBtn.addEventListener("click", () => window.scrollTo({ top: 0, behavior: "smooth" }));
    document.body.appendChild(topBtn);

    const onScroll = () => {
      const scrollTop = window.scrollY;
      const maxScroll = document.documentElement.scrollHeight - window.innerHeight;
      progress.style.width = maxScroll > 0 ? `${Math.min(100, (scrollTop / maxScroll) * 100)}%` : "0%";
      topBtn.classList.toggle("visible", scrollTop > 380);

      if (targets.length) {
        let currentId = targets[0].id;
        for (const el of targets) {
          if (el.getBoundingClientRect().top <= 140) currentId = el.id;
        }
        railLinks.forEach((a) => {
          a.classList.toggle("active", a.getAttribute("href") === `#${currentId}`);
        });
      }
    };

    window.addEventListener("scroll", onScroll, { passive: true });
    onScroll();
  }

  window.renderBenchmarkChart = function (canvasId, config) {
    const canvas = document.getElementById(canvasId);
    if (!canvas) return;

    function draw() {
      const parent = canvas.parentElement;
      const width = parent.clientWidth || 640;
      const height = parent.clientHeight || 310;
      const dpr = window.devicePixelRatio || 1;

      canvas.width = width * dpr;
      canvas.height = height * dpr;
      canvas.style.width = `${width}px`;
      canvas.style.height = `${height}px`;

      const ctx = canvas.getContext("2d");
      ctx.scale(dpr, dpr);

      const styles = getComputedStyle(document.documentElement);
      const bg = styles.getPropertyValue("--bg-elevated").trim() || "#ffffff";
      const ink = styles.getPropertyValue("--ink").trim() || "#0f172a";
      const muted = styles.getPropertyValue("--ink-muted").trim() || "#475569";
      const border = styles.getPropertyValue("--border").trim() || "#e2e8f0";

      ctx.fillStyle = bg;
      ctx.fillRect(0, 0, width, height);

      const pad = { top: 42, right: 26, bottom: 52, left: 78 };
      const plotW = width - pad.left - pad.right;
      const plotH = height - pad.top - pad.bottom;

      const allValues = config.series.flatMap((s) => s.data);
      const maxVal = Math.max(...allValues, 1) * 1.12;
      const minVal = 0;

      ctx.strokeStyle = border;
      ctx.fillStyle = muted;
      ctx.font = '11.5px "JetBrains Mono", monospace';
      ctx.lineWidth = 1;

      const ticks = 5;
      for (let i = 0; i <= ticks; i++) {
        const y = pad.top + (plotH * i) / ticks;
        const val = maxVal - ((maxVal - minVal) * i) / ticks;
        ctx.beginPath();
        ctx.moveTo(pad.left, y);
        ctx.lineTo(pad.left + plotW, y);
        ctx.stroke();

        const labelText = val >= 100 ? val.toFixed(0) : (val >= 10 ? val.toFixed(1) : val.toFixed(2));
        ctx.textAlign = "right";
        ctx.textBaseline = "middle";
        ctx.fillText(labelText, pad.left - 10, y);
      }

      ctx.strokeStyle = muted;
      ctx.beginPath();
      ctx.moveTo(pad.left, pad.top);
      ctx.lineTo(pad.left, pad.top + plotH);
      ctx.lineTo(pad.left + plotW, pad.top + plotH);
      ctx.stroke();

      const n = config.labels.length;
      ctx.textAlign = "center";
      ctx.textBaseline = "top";
      config.labels.forEach((lbl, idx) => {
        const x = n === 1 ? pad.left + plotW / 2 : pad.left + (plotW * idx) / (n - 1);
        ctx.fillStyle = muted;
        ctx.fillText(String(lbl), x, pad.top + plotH + 10);
      });

      ctx.fillStyle = ink;
      ctx.font = '600 12px "Inter", sans-serif';
      ctx.textAlign = "center";
      ctx.fillText(config.xLabel || "Input Size", pad.left + plotW / 2, height - 16);

      ctx.save();
      ctx.translate(14, pad.top + plotH / 2);
      ctx.rotate(-Math.PI / 2);
      ctx.fillText(config.yLabel || "Time (ms)", 0, 0);
      ctx.restore();

      config.series.forEach((s) => {
        ctx.strokeStyle = s.color;
        ctx.fillStyle = s.color;
        ctx.lineWidth = 2.4;
        ctx.beginPath();
        s.data.forEach((val, idx) => {
          const x = n === 1 ? pad.left + plotW / 2 : pad.left + (plotW * idx) / (n - 1);
          const y = pad.top + plotH - ((val - minVal) / (maxVal - minVal)) * plotH;
          if (idx === 0) ctx.moveTo(x, y);
          else ctx.lineTo(x, y);
        });
        ctx.stroke();

        s.data.forEach((val, idx) => {
          const x = n === 1 ? pad.left + plotW / 2 : pad.left + (plotW * idx) / (n - 1);
          const y = pad.top + plotH - ((val - minVal) / (maxVal - minVal)) * plotH;
          ctx.beginPath();
          ctx.arc(x, y, 3.8, 0, Math.PI * 2);
          ctx.fill();
        });
      });

      let legendX = pad.left;
      ctx.font = '600 12px "Inter", sans-serif';
      ctx.textAlign = "left";
      ctx.textBaseline = "middle";
      config.series.forEach((s) => {
        ctx.fillStyle = s.color;
        ctx.fillRect(legendX, 14, 14, 3.5);
        ctx.fillStyle = ink;
        ctx.fillText(s.name, legendX + 20, 16);
        legendX += ctx.measureText(s.name).width + 42;
      });
    }

    draw();
    window.addEventListener("resize", draw);
    window.addEventListener("daa-theme-changed", draw);

    if (config.downloadBtnId) {
      const btn = document.getElementById(config.downloadBtnId);
      if (btn) {
        btn.addEventListener("click", () => {
          const link = document.createElement("a");
          link.download = config.fileName || `${canvasId}.png`;
          link.href = canvas.toDataURL("image/png");
          link.click();
        });
      }
    }
  };

  document.addEventListener("DOMContentLoaded", () => {
    initTheme();
    initMobileNav();
    initCopyButtons();
    initScrollEnhancements();
  });
})();
