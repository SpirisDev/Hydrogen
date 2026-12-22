// Hydrogen website interactions
const menuButton = document.querySelector('.menu-toggle');
const nav = document.querySelector('.nav');
if (menuButton && nav) menuButton.addEventListener('click', () => nav.classList.toggle('open'));

document.querySelectorAll('.copy-code').forEach(button => {
  button.addEventListener('click', async () => {
    const value = button.dataset.copy || '';
    try {
      await navigator.clipboard.writeText(value);
      const old = button.textContent;
      button.textContent = 'COPIED';
      setTimeout(() => button.textContent = old, 1300);
    } catch {
      button.textContent = 'SELECT CODE';
      setTimeout(() => button.textContent = 'COPY', 1300);
    }
  });
});

const search = document.getElementById('api-search');
if (search) {
  const cards = [...document.querySelectorAll('.api-card')];
  search.addEventListener('input', () => {
    const query = search.value.toLowerCase().trim();
    cards.forEach(card => {
      const haystack = (card.innerText + ' ' + (card.dataset.search || '')).toLowerCase();
      card.hidden = !haystack.includes(query);
    });
  });
}

const observer = new IntersectionObserver(entries => {
  entries.forEach(entry => {
    if (entry.isIntersecting) {
      entry.target.classList.add('visible');
      observer.unobserve(entry.target);
    }
  });
}, { threshold: 0.12 });
document.querySelectorAll('.feature-card, .api-card, .example-card, .timeline-item, .section-head').forEach(el => {
  el.classList.add('reveal');
  observer.observe(el);
});
