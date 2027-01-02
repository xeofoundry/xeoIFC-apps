// GitHub Pages cannot send the two headers with which a browser lets the workers of a page share memory. This service
// worker puts them on the viewer page, which registers it (web/src/isolation.ts), and on its workers, so that a model loads
// on all cores there too. It keeps nothing, and every other request goes its usual way.
self.addEventListener('fetch', (event) => {
  const { request } = event;
  const path = new URL(request.url).pathname;
  const root = new URL(self.registration.scope).pathname;
  const isViewer = request.destination === 'document' && (path === root || path === `${root}index.html`);
  if (!isViewer && request.destination !== 'worker') return;
  event.respondWith(fetch(request).then(({ body, status, statusText, headers }) => {
    const isolated = new Headers(headers);
    isolated.set('Cross-Origin-Opener-Policy', 'same-origin');
    isolated.set('Cross-Origin-Embedder-Policy', 'require-corp');
    return new Response(body, { status, statusText, headers: isolated });
  }));
});
