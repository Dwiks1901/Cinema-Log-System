import { FormEvent, ReactNode, useEffect, useMemo, useState } from "react";
import { Clapperboard, Users, Link2, BarChart3, Trash2, Search, Plus, Star, X, CheckCircle2, AlertCircle, Database, RotateCcw } from "lucide-react";
import { useStore, Result } from "./store";

type Page = "film" | "penonton" | "relasi" | "laporan";
type Store = ReturnType<typeof useStore>;

export default function App() {
  const store = useStore();
  const [page, setPage] = useState<Page>("film");
  const [toast, setToast] = useState<(Result & { k: number }) | null>(null);

  const notify = (r: Result) => setToast({ ...r, k: Date.now() });
  useEffect(() => {
    if (!toast) return;
    const t = setTimeout(() => setToast(null), 4000);
    return () => clearTimeout(t);
  }, [toast]);

  const { data } = store;
  const nav: { id: Page; label: string; icon: ReactNode; count?: number }[] = [
    { id: "film", label: "Film", icon: <Clapperboard size={18} />, count: data.film.length },
    { id: "penonton", label: "Penonton", icon: <Users size={18} />, count: data.penonton.length },
    { id: "relasi", label: "Relasi Menonton", icon: <Link2 size={18} />, count: data.relasi.length },
    { id: "laporan", label: "Laporan", icon: <BarChart3 size={18} /> },
  ];
  const isEmpty = !data.film.length && !data.penonton.length && !data.relasi.length;

  return (
    <div className="shell">
      <aside className="side">
        <div className="brand">
          <span className="brand-mark"><Clapperboard size={20} /></span>
          <div>
            <div className="brand-name">Cinema Log</div>
            <div className="brand-sub">Sistem pencatatan penonton</div>
          </div>
        </div>
        <nav>
          {nav.map((n) => (
            <button key={n.id} className={"nav-item" + (page === n.id ? " active" : "")} onClick={() => setPage(n.id)}>
              {n.icon}
              <span>{n.label}</span>
              {n.count !== undefined && <em>{n.count}</em>}
            </button>
          ))}
        </nav>
        <div className="side-foot">
          <button className="ghost" onClick={store.loadSample}><Database size={15} /> Muat data contoh</button>
          <button className="ghost" onClick={() => confirm("Hapus semua data?") && store.reset()}><RotateCcw size={15} /> Kosongkan data</button>
        </div>
      </aside>

      <main className="main">
        {isEmpty && (
          <div className="banner">
            Belum ada data. Tambahkan film dan penonton, atau <button onClick={store.loadSample}>muat data contoh</button>.
          </div>
        )}
        {page === "film" && <FilmPage s={store} notify={notify} />}
        {page === "penonton" && <PenontonPage s={store} notify={notify} />}
        {page === "relasi" && <RelasiPage s={store} notify={notify} />}
        {page === "laporan" && <LaporanPage s={store} />}
      </main>

      {toast && (
        <div key={toast.k} className={"toast " + (toast.ok ? "ok" : "err")}>
          {toast.ok ? <CheckCircle2 size={18} /> : <AlertCircle size={18} />}
          <span>{toast.msg}</span>
          <button onClick={() => setToast(null)} aria-label="Tutup"><X size={14} /></button>
        </div>
      )}
    </div>
  );
}

/* ---------- komponen bersama ---------- */

function Header({ title, desc }: { title: string; desc: string }) {
  return (
    <header className="head">
      <h1>{title}</h1>
      <p>{desc}</p>
    </header>
  );
}

function Field({ label, children }: { label: string; children: ReactNode }) {
  return (
    <label className="field">
      <span>{label}</span>
      {children}
    </label>
  );
}

function SearchBox({ value, onChange, placeholder }: { value: string; onChange: (v: string) => void; placeholder: string }) {
  return (
    <div className="search">
      <Search size={16} />
      <input value={value} onChange={(e) => onChange(e.target.value)} placeholder={placeholder} />
    </div>
  );
}

function Empty({ text }: { text: string }) {
  return <div className="empty">{text}</div>;
}

function Rating({ n }: { n: number }) {
  return (
    <span className="rating"><Star size={13} fill="currentColor" />{n}<small>/10</small></span>
  );
}

const idx = (s: string) => s.trim();

/* ---------- Film ---------- */

function FilmPage({ s, notify }: { s: Store; notify: (r: Result) => void }) {
  const [f, setF] = useState({ id: "", judul: "", genre: "", durasi: "" });
  const [q, setQ] = useState("");

  const submit = (e: FormEvent) => {
    e.preventDefault();
    const r = s.insertFilm({ id: idx(f.id), judul: idx(f.judul), genre: idx(f.genre), durasi: Number(f.durasi) });
    notify(r);
    if (r.ok) setF({ id: "", judul: "", genre: "", durasi: "" });
  };

  const list = s.data.film.filter((x) => (x.id + x.judul + x.genre).toLowerCase().includes(q.toLowerCase()));

  return (
    <>
      <Header title="Data Film" desc="Tambah, cari, dan hapus film. Menghapus film juga menghapus relasi penontonnya." />
      <div className="grid">
        <form className="card form" onSubmit={submit}>
          <h2>Tambah film</h2>
          <Field label="ID Film"><input required value={f.id} onChange={(e) => setF({ ...f, id: e.target.value })} placeholder="F01" /></Field>
          <Field label="Judul"><input required value={f.judul} onChange={(e) => setF({ ...f, judul: e.target.value })} placeholder="Judul film" /></Field>
          <Field label="Genre"><input required value={f.genre} onChange={(e) => setF({ ...f, genre: e.target.value })} placeholder="Drama" /></Field>
          <Field label="Durasi (menit)"><input required type="number" min={1} max={1000} value={f.durasi} onChange={(e) => setF({ ...f, durasi: e.target.value })} placeholder="120" /></Field>
          <button className="primary"><Plus size={16} /> Simpan film</button>
        </form>

        <section className="card list">
          <div className="list-head">
            <h2>Daftar film</h2>
            <SearchBox value={q} onChange={setQ} placeholder="Cari ID, judul, genre" />
          </div>
          {list.length === 0 ? <Empty text={s.data.film.length ? "Tidak ada film yang cocok." : "Belum ada film."} /> : (
            <table>
              <thead><tr><th>ID</th><th>Judul</th><th>Genre</th><th>Durasi</th><th>Penonton</th><th /></tr></thead>
              <tbody>
                {list.map((x) => (
                  <tr key={x.id}>
                    <td className="mono">{x.id}</td>
                    <td className="strong">{x.judul}</td>
                    <td><span className="chip">{x.genre}</span></td>
                    <td>{x.durasi} mnt</td>
                    <td>{s.data.relasi.filter((r) => r.idFilm === x.id).length}</td>
                    <td className="act"><button className="icon danger" aria-label="Hapus" onClick={() => notify(s.deleteFilm(x.id))}><Trash2 size={16} /></button></td>
                  </tr>
                ))}
              </tbody>
            </table>
          )}
        </section>
      </div>
    </>
  );
}

/* ---------- Penonton ---------- */

function PenontonPage({ s, notify }: { s: Store; notify: (r: Result) => void }) {
  const [f, setF] = useState({ id: "", nama: "", umur: "", kota: "" });
  const [q, setQ] = useState("");

  const submit = (e: FormEvent) => {
    e.preventDefault();
    const r = s.insertPenonton({ id: idx(f.id), nama: idx(f.nama), umur: Number(f.umur), kota: idx(f.kota) });
    notify(r);
    if (r.ok) setF({ id: "", nama: "", umur: "", kota: "" });
  };

  const list = s.data.penonton.filter((x) => (x.id + x.nama + x.kota).toLowerCase().includes(q.toLowerCase()));

  return (
    <>
      <Header title="Data Penonton" desc="Kelola penonton. Menghapus penonton juga menghapus relasi film miliknya." />
      <div className="grid">
        <form className="card form" onSubmit={submit}>
          <h2>Tambah penonton</h2>
          <Field label="ID Penonton"><input required value={f.id} onChange={(e) => setF({ ...f, id: e.target.value })} placeholder="P01" /></Field>
          <Field label="Nama"><input required value={f.nama} onChange={(e) => setF({ ...f, nama: e.target.value })} placeholder="Nama lengkap" /></Field>
          <Field label="Umur"><input required type="number" min={1} max={120} value={f.umur} onChange={(e) => setF({ ...f, umur: e.target.value })} placeholder="21" /></Field>
          <Field label="Kota asal"><input required value={f.kota} onChange={(e) => setF({ ...f, kota: e.target.value })} placeholder="Bandung" /></Field>
          <button className="primary"><Plus size={16} /> Simpan penonton</button>
        </form>

        <section className="card list">
          <div className="list-head">
            <h2>Daftar penonton</h2>
            <SearchBox value={q} onChange={setQ} placeholder="Cari ID, nama, kota" />
          </div>
          {list.length === 0 ? <Empty text={s.data.penonton.length ? "Tidak ada penonton yang cocok." : "Belum ada penonton."} /> : (
            <table>
              <thead><tr><th>ID</th><th>Nama</th><th>Umur</th><th>Kota</th><th>Film</th><th /></tr></thead>
              <tbody>
                {list.map((x) => (
                  <tr key={x.id}>
                    <td className="mono">{x.id}</td>
                    <td className="strong">{x.nama}</td>
                    <td>{x.umur} th</td>
                    <td>{x.kota}</td>
                    <td>{s.data.relasi.filter((r) => r.idPenonton === x.id).length}</td>
                    <td className="act"><button className="icon danger" aria-label="Hapus" onClick={() => notify(s.deletePenonton(x.id))}><Trash2 size={16} /></button></td>
                  </tr>
                ))}
              </tbody>
            </table>
          )}
        </section>
      </div>
    </>
  );
}

/* ---------- Relasi ---------- */

function RelasiPage({ s, notify }: { s: Store; notify: (r: Result) => void }) {
  const today = new Date().toISOString().slice(0, 10);
  const [f, setF] = useState({ idFilm: "", idPenonton: "", tanggal: today, rating: 8 });
  const [cek, setCek] = useState({ idFilm: "", idPenonton: "" });
  const { film, penonton, relasi } = s.data;

  const submit = (e: FormEvent) => {
    e.preventDefault();
    const r = s.insertRelasi(f);
    notify(r);
    if (r.ok) setF({ ...f, idFilm: "", idPenonton: "" });
  };

  const cekHasil = useMemo(() => {
    if (!cek.idFilm || !cek.idPenonton) return null;
    const fl = film.find((x) => x.id === cek.idFilm);
    const p = penonton.find((x) => x.id === cek.idPenonton);
    if (!fl || !p) return null;
    const r = relasi.find((x) => x.idFilm === fl.id && x.idPenonton === p.id);
    return r
      ? { ok: true, text: `${p.nama} menonton ${fl.judul} pada ${r.tanggal}.`, rating: r.rating }
      : { ok: false, text: `${p.nama} dan ${fl.judul} tidak memiliki relasi.` };
  }, [cek, film, penonton, relasi]);

  const filmOpts = film.map((x) => <option key={x.id} value={x.id}>{x.id} · {x.judul}</option>);
  const pOpts = penonton.map((x) => <option key={x.id} value={x.id}>{x.id} · {x.nama}</option>);
  const nf = (id: string) => film.find((x) => x.id === id)?.judul ?? id;
  const np = (id: string) => penonton.find((x) => x.id === id)?.nama ?? id;

  return (
    <>
      <Header title="Relasi Menonton" desc="Catat penonton yang menonton sebuah film, lengkap dengan tanggal dan rating." />
      <div className="grid">
        <div className="stack">
          <form className="card form" onSubmit={submit}>
            <h2>Catat tontonan</h2>
            <Field label="Film"><select required value={f.idFilm} onChange={(e) => setF({ ...f, idFilm: e.target.value })}><option value="">Pilih film</option>{filmOpts}</select></Field>
            <Field label="Penonton"><select required value={f.idPenonton} onChange={(e) => setF({ ...f, idPenonton: e.target.value })}><option value="">Pilih penonton</option>{pOpts}</select></Field>
            <Field label="Tanggal menonton"><input required type="date" value={f.tanggal} onChange={(e) => setF({ ...f, tanggal: e.target.value })} /></Field>
            <Field label={`Rating: ${f.rating} / 10`}>
              <div className="stars">
                {Array.from({ length: 10 }, (_, i) => i + 1).map((n) => (
                  <button type="button" key={n} className={n <= f.rating ? "on" : ""} onClick={() => setF({ ...f, rating: n })} aria-label={`Rating ${n}`}>
                    <Star size={18} fill="currentColor" />
                  </button>
                ))}
              </div>
            </Field>
            <button className="primary" disabled={!film.length || !penonton.length}><Plus size={16} /> Simpan relasi</button>
            {(!film.length || !penonton.length) && <p className="hint">Tambahkan minimal satu film dan satu penonton terlebih dahulu.</p>}
          </form>

          <div className="card form">
            <h2>Cek relasi</h2>
            <Field label="Film"><select value={cek.idFilm} onChange={(e) => setCek({ ...cek, idFilm: e.target.value })}><option value="">Pilih film</option>{filmOpts}</select></Field>
            <Field label="Penonton"><select value={cek.idPenonton} onChange={(e) => setCek({ ...cek, idPenonton: e.target.value })}><option value="">Pilih penonton</option>{pOpts}</select></Field>
            {cekHasil && (
              <div className={"result " + (cekHasil.ok ? "ok" : "no")}>
                {cekHasil.ok ? <CheckCircle2 size={18} /> : <AlertCircle size={18} />}
                <span>{cekHasil.text}</span>
                {cekHasil.rating && <Rating n={cekHasil.rating} />}
              </div>
            )}
          </div>
        </div>

        <section className="card list">
          <div className="list-head"><h2>Riwayat menonton</h2></div>
          {relasi.length === 0 ? <Empty text="Belum ada relasi." /> : (
            <table>
              <thead><tr><th>Penonton</th><th>Film</th><th>Tanggal</th><th>Rating</th><th /></tr></thead>
              <tbody>
                {relasi.map((r) => (
                  <tr key={r.idFilm + r.idPenonton}>
                    <td className="strong">{np(r.idPenonton)} <span className="mono muted">{r.idPenonton}</span></td>
                    <td>{nf(r.idFilm)} <span className="mono muted">{r.idFilm}</span></td>
                    <td>{r.tanggal}</td>
                    <td><Rating n={r.rating} /></td>
                    <td className="act"><button className="icon danger" aria-label="Hapus" onClick={() => notify(s.deleteRelasi(r.idFilm, r.idPenonton))}><Trash2 size={16} /></button></td>
                  </tr>
                ))}
              </tbody>
            </table>
          )}
        </section>
      </div>
    </>
  );
}

/* ---------- Laporan ---------- */

function LaporanPage({ s }: { s: Store }) {
  const [mode, setMode] = useState<"film" | "penonton">("film");
  const { film, penonton, relasi } = s.data;
  const avg = relasi.length ? (relasi.reduce((a, r) => a + r.rating, 0) / relasi.length).toFixed(1) : "-";
  const top = [...film].sort((a, b) => relasi.filter((r) => r.idFilm === b.id).length - relasi.filter((r) => r.idFilm === a.id).length)[0];

  return (
    <>
      <Header title="Laporan" desc="Ringkasan setiap film beserta penontonnya, atau sebaliknya." />
      <div className="stats">
        <div className="stat"><span>Total film</span><b>{film.length}</b></div>
        <div className="stat"><span>Total penonton</span><b>{penonton.length}</b></div>
        <div className="stat"><span>Rata-rata rating</span><b>{avg}</b></div>
        <div className="stat"><span>Film terpopuler</span><b className="small">{top && relasi.some((r) => r.idFilm === top.id) ? top.judul : "-"}</b></div>
      </div>

      <div className="seg">
        <button className={mode === "film" ? "on" : ""} onClick={() => setMode("film")}>Film beserta penonton</button>
        <button className={mode === "penonton" ? "on" : ""} onClick={() => setMode("penonton")}>Penonton beserta film</button>
      </div>

      <div className="cards">
        {mode === "film" && (film.length === 0 ? <Empty text="List film kosong." /> : film.map((fl) => {
          const rs = relasi.filter((r) => r.idFilm === fl.id);
          return (
            <article className="card group" key={fl.id}>
              <div className="group-head">
                <div>
                  <h3>{fl.judul}</h3>
                  <p><span className="mono">{fl.id}</span> · {fl.genre} · {fl.durasi} mnt</p>
                </div>
                <div className="count"><b>{rs.length}</b><span>penonton</span></div>
              </div>
              {rs.length === 0 ? <p className="muted-line">Belum ada penonton.</p> : (
                <ul>{rs.map((r) => {
                  const p = penonton.find((x) => x.id === r.idPenonton);
                  return <li key={r.idPenonton}><span>{p?.nama} <span className="mono muted">{r.idPenonton}</span></span><span className="meta">{r.tanggal}<Rating n={r.rating} /></span></li>;
                })}</ul>
              )}
            </article>
          );
        }))}

        {mode === "penonton" && (penonton.length === 0 ? <Empty text="List penonton kosong." /> : penonton.map((p) => {
          const rs = relasi.filter((r) => r.idPenonton === p.id);
          return (
            <article className="card group" key={p.id}>
              <div className="group-head">
                <div>
                  <h3>{p.nama}</h3>
                  <p><span className="mono">{p.id}</span> · {p.umur} th · {p.kota}</p>
                </div>
                <div className="count"><b>{rs.length}</b><span>film</span></div>
              </div>
              {rs.length === 0 ? <p className="muted-line">Belum menonton film apa pun.</p> : (
                <ul>{rs.map((r) => {
                  const fl = film.find((x) => x.id === r.idFilm);
                  return <li key={r.idFilm}><span>{fl?.judul} <span className="mono muted">{r.idFilm}</span></span><span className="meta">{r.tanggal}<Rating n={r.rating} /></span></li>;
                })}</ul>
              )}
            </article>
          );
        }))}
      </div>
    </>
  );
}
