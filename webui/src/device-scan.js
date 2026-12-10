export function initDeviceScan(button, status, refreshDevices) {
  let polling = false;

  function show(message, kind = 'info') {
    status.textContent = message;
    status.className = `devices-status ${kind}`;
  }

  function busy(value) {
    button.disabled = value;
    button.textContent = value ? 'Scanning…' : 'Scan';
  }

  async function poll() {
    if (polling) return;
    polling = true;
    busy(true);
    try {
      const response = await fetch('/api/devices/scan', { headers: { Accept: 'application/json' } });
      if (!response.ok) throw new Error('Failed to read scan progress. Click Scan to reconnect.');
      const scan = await response.json();
      if (scan.running) {
        show(`Scanning addresses: ${scan.checked}/${scan.total}. Found: ${scan.found}. Added: ${scan.added}.`);
        setTimeout(poll, 750);
      } else {
        busy(false);
        if (scan.started) {
          await refreshDevices();
          const summary = `Found: ${scan.found}. Added: ${scan.added}. Already saved: ${scan.existing}. Incomplete responses: ${scan.incomplete}.`;
          show(scan.error ? `${scan.error} ${summary}` : `Scan complete. ${summary}`,
            scan.error || scan.incomplete ? 'error' : 'success');
        }
      }
    } catch (error) {
      busy(false);
      show(error.message || 'Connection lost. Click Scan to reconnect.', 'error');
    } finally {
      polling = false;
    }
  }

  button.addEventListener('click', async () => {
    busy(true);
    show('Starting scan of DALI addresses 0–63…');
    try {
      const response = await fetch('/api/devices/scan', {
        method: 'POST', headers: { Accept: 'application/json' }
      });
      // A scan survives page reloads and can also be started from another browser.
      if (!response.ok && response.status !== 409) {
        const payload = await response.json();
        throw new Error(payload.error || 'Failed to start scan.');
      }
      await poll();
    } catch (error) {
      busy(false);
      show(error.message || 'Failed to start scan.', 'error');
    }
  });

  // Reattach to a scan started before a page reload.
  void poll();
}