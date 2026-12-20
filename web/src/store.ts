import { useEffect, useRef, useState } from "react";

export interface Film { id: string; judul: string; genre: string; durasi: number }
export interface Penonton { id: string; nama: string; umur: number; kota: string }
export interface Relasi { idFilm: string; idPenonton: string; tanggal: string; rating: number }
export interface Data { film: Film[]; penonton: Penonton[]; relasi: Relasi[] }
export interface Result { ok: boolean; msg: string }

const KEY = "cinema-log-system-v1";
const empty: Data = { film: [], penonton: [], relasi: [] };

export const sample: Data = {
  film: [
    { id: "F01", judul: "Laskar Pelangi", genre: "Drama", durasi: 125 },
    { id: "F02", judul: "Pengabdi Setan", genre: "Horor", durasi: 107 },
    { id: "F03", judul: "Gundala", genre: "Aksi", durasi: 123 },
  ],
  penonton: [
    { id: "P01", nama: "Aulia Rahma", umur: 22, kota: "Bandung" },
    { id: "P02", nama: "Bagas Pratama", umur: 27, kota: "Jakarta" },
    { id: "P03", nama: "Citra Dewi", umur: 19, kota: "Surabaya" },
  ],
  relasi: [
    { idFilm: "F01", idPenonton: "P01", tanggal: "2025-03-02", rating: 9 },
    { idFilm: "F01", idPenonton: "P02", tanggal: "2025-03-05", rating: 8 },
    { idFilm: "F02", idPenonton: "P01", tanggal: "2025-03-10", rating: 7 },
    { idFilm: "F03", idPenonton: "P03", tanggal: "2025-03-12", rating: 10 },
  ],
};

function load(): Data {
  try {
    const raw = localStorage.getItem(KEY);
    if (raw) return { ...empty, ...JSON.parse(raw) };
  } catch {}
  return empty;
}

export function useStore() {
  const [data, setData] = useState<Data>(load);
  useEffect(() => {
    localStorage.setItem(KEY, JSON.stringify(data));
  }, [data]);

  // Setiap aksi memeriksa data terbaru lalu mengembalikan pesan hasil, seperti
  // pesan [BERHASIL]/[GAGAL] pada program C++.
  const ref = useRef(data);
  ref.current = data;
  const run = (fn: (d: Data) => { next?: Data; res: Result }): Result => {
    const r = fn(ref.current);
    if (r.next) {
      ref.current = r.next;
      setData(r.next);
    }
    return r.res;
  };

  const fail = (msg: string) => ({ res: { ok: false, msg } });

  return {
    data,
    loadSample: () => setData(sample),
    reset: () => setData(empty),

    insertFilm: (f: Film) =>
      run((d) => {
        if (d.film.some((x) => x.id === f.id))
          return fail(`ID Film '${f.id}' sudah digunakan. ID film harus unik.`);
        return { next: { ...d, film: [...d.film, f] }, res: { ok: true, msg: `Film '${f.judul}' (${f.id}) berhasil ditambahkan.` } };
      }),

    deleteFilm: (id: string) =>
      run((d) => {
        const f = d.film.find((x) => x.id === id);
        if (!f) return fail(`Film dengan ID '${id}' tidak ditemukan.`);
        const n = d.relasi.filter((r) => r.idFilm === id).length;
        return {
          next: { ...d, film: d.film.filter((x) => x.id !== id), relasi: d.relasi.filter((r) => r.idFilm !== id) },
          res: { ok: true, msg: `Film '${f.judul}' dihapus.${n ? ` ${n} relasi ikut dihapus.` : ""}` },
        };
      }),

    insertPenonton: (p: Penonton) =>
      run((d) => {
        if (d.penonton.some((x) => x.id === p.id))
          return fail(`ID Penonton '${p.id}' sudah digunakan. ID penonton harus unik.`);
        return { next: { ...d, penonton: [...d.penonton, p] }, res: { ok: true, msg: `Penonton '${p.nama}' (${p.id}) berhasil ditambahkan.` } };
      }),

    deletePenonton: (id: string) =>
      run((d) => {
        const p = d.penonton.find((x) => x.id === id);
        if (!p) return fail(`Penonton dengan ID '${id}' tidak ditemukan.`);
        const n = d.relasi.filter((r) => r.idPenonton === id).length;
        return {
          next: { ...d, penonton: d.penonton.filter((x) => x.id !== id), relasi: d.relasi.filter((r) => r.idPenonton !== id) },
          res: { ok: true, msg: `Penonton '${p.nama}' dihapus.${n ? ` ${n} relasi ikut dihapus.` : ""}` },
        };
      }),

    insertRelasi: (r: Relasi) =>
      run((d) => {
        const f = d.film.find((x) => x.id === r.idFilm);
        if (!f) return fail(`Film dengan ID '${r.idFilm}' tidak ditemukan.`);
        const p = d.penonton.find((x) => x.id === r.idPenonton);
        if (!p) return fail(`Penonton dengan ID '${r.idPenonton}' tidak ditemukan.`);
        if (d.relasi.some((x) => x.idFilm === r.idFilm && x.idPenonton === r.idPenonton))
          return fail(`Relasi antara film '${r.idFilm}' dan penonton '${r.idPenonton}' sudah ada.`);
        if (r.rating < 1 || r.rating > 10) return fail("Rating harus bernilai 1 sampai 10.");
        return { next: { ...d, relasi: [...d.relasi, r] }, res: { ok: true, msg: `'${p.nama}' menonton '${f.judul}' berhasil dicatat.` } };
      }),

    deleteRelasi: (idFilm: string, idPenonton: string) =>
      run((d) => {
        if (!d.relasi.some((x) => x.idFilm === idFilm && x.idPenonton === idPenonton))
          return fail(`Relasi antara film '${idFilm}' dan penonton '${idPenonton}' tidak ditemukan.`);
        return {
          next: { ...d, relasi: d.relasi.filter((x) => !(x.idFilm === idFilm && x.idPenonton === idPenonton)) },
          res: { ok: true, msg: "Relasi berhasil dihapus." },
        };
      }),
  };
}
