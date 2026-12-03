const pages = [
  { id: "puzzles", label: "Puzzles" },
  { id: "simulator", label: "Simulator" },
];

export default function Header({ page }) {
  return (
    <header className="site-header">
      <div className="shell header-content">
        <div className="brand">Scheduler Lab</div>
        <nav className="page-nav" aria-label="Pages">
          {pages.map(({ id, label }) => (
            <a key={id} href={`#${id}`} aria-current={page === id ? "page" : undefined}>{label}</a>
          ))}
        </nav>
      </div>
    </header>
  );
}
