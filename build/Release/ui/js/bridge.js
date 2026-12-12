(() => {
  const pending = new Map();
  let seq = 0;

  function parseIncoming(raw) {
    if (typeof raw === "string") return JSON.parse(raw);
    return raw;
  }

  if (window.chrome && window.chrome.webview) {
    window.chrome.webview.addEventListener("message", (event) => {
      let msg;
      try {
        msg = parseIncoming(event.data);
      } catch {
        return;
      }
      if (!msg || !msg.requestId) return;
      const entry = pending.get(msg.requestId);
      if (!entry) return;
      pending.delete(msg.requestId);
      clearTimeout(entry.timer);
      entry.resolve(msg);
    });
  }

  async function call(action, payload = {}, sessionToken = "") {
    if (!window.chrome || !window.chrome.webview) {
      throw new Error("WebView2 host unavailable");
    }

    const requestId = `req-${++seq}-${Date.now()}`;
    const envelope = { requestId, sessionToken, action, payload };

    const response = await new Promise((resolve, reject) => {
      const timer = setTimeout(() => {
        pending.delete(requestId);
        reject(new Error("Request timed out"));
      }, 15000);

      pending.set(requestId, { resolve, reject, timer });
      try {
        window.chrome.webview.postMessage(envelope);
      } catch (err) {
        clearTimeout(timer);
        pending.delete(requestId);
        reject(err);
      }
    });

    if (
      window.NexusApp &&
      typeof window.NexusApp.setReconnecting === "function"
    ) {
      window.NexusApp.setReconnecting(false);
    }

    if (!response.ok) {
      const msg = response.error || "Request failed";
      if (
        msg === "Host unreachable" &&
        window.NexusApp &&
        typeof window.NexusApp.setReconnecting === "function"
      ) {
        window.NexusApp.setReconnecting(true);
      }
      if (
        sessionToken &&
        (msg === "Session expired or invalid" ||
          msg === "Authentication required") &&
        window.NexusApp &&
        typeof window.NexusApp.expireSession === "function"
      ) {
        window.NexusApp.expireSession();
      }
      throw new Error(msg);
    }

    return response.data;
  }

  window.NexusBridge = { call };
})();
