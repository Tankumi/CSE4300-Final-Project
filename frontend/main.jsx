import { StrictMode, useEffect, useLayoutEffect, useState } from "react";
import { createRoot } from "react-dom/client";
import App from "./App.jsx";
import Header from "./Header.jsx";
import Simulator from "./Simulator.jsx";
import "./styles.css";

const readPage = () => (window.location.hash === "#simulator" ? "simulator" : "puzzles");

function Root() {
  const [page, setPage] = useState(readPage);

  useEffect(() => {
    const update = () => setPage(readPage());
    window.addEventListener("hashchange", update);
    return () => window.removeEventListener("hashchange", update);
  }, []);

  useLayoutEffect(() => {
    document.title = page === "simulator" ? "Simulator · Scheduler Lab" : "Puzzles · Scheduler Lab";
    window.scrollTo(0, 0);
  }, [page]);

  // Hide the other page instead of removing it, so unfinished work is kept.
  return (
    <>
      <Header page={page} />
      <div hidden={page !== "puzzles"}><App /></div>
      <div hidden={page !== "simulator"}><Simulator /></div>
    </>
  );
}

createRoot(document.getElementById("root")).render(
  <StrictMode>
    <Root />
  </StrictMode>,
);
