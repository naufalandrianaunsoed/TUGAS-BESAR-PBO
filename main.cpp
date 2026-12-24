// Simulasi SPKLU - Proyek 5 PBO (C++17)
// Catatan: tarif, daya, tegangan, batas arus, dan kurva baterai adalah ANGKA CONTOH untuk simulasi.
#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

const double TARIF_PER_KWH = 2500.0; // rupiah, contoh

// ================= KENDARAAN =================
class KendaraanListrik {            // abstrak
private:                            // enkapsulasi
    string plat;
    double kapasitas;               // kWh
    double soc;                     // persen 0-100
protected:
    void tambahEnergi(double kwh) { // SOC hanya bisa diubah lewat sini
        if (kwh > 0) soc = min(100.0, soc + kwh / kapasitas * 100.0);
    }
public:
    KendaraanListrik(string p, double kap, double socAwal)
        : plat(p), kapasitas(kap), soc(max(0.0, min(100.0, socAwal))) {}
    virtual ~KendaraanListrik() { cout << "[Destruktor] Kendaraan " << plat << "\n"; }

    virtual void terimaArus(double kwh) = 0;
    virtual double getSOC() const = 0;
    virtual double getKapasitasBaterai() const = 0;
    virtual string jenis() const = 0;
    string getPlat() const { return plat; }
};
// Implementasi dasar, dipakai ulang oleh kelas turunan
double KendaraanListrik::getSOC() const { return soc; }
double KendaraanListrik::getKapasitasBaterai() const { return kapasitas; }

class MobilListrik : public KendaraanListrik {
public:
    MobilListrik(string p, double soc) : KendaraanListrik(p, 60, soc) {}
    void terimaArus(double kwh) override { tambahEnergi(getSOC() < 80 ? kwh : kwh * 0.5); }
    double getSOC() const override { return KendaraanListrik::getSOC(); }
    double getKapasitasBaterai() const override { return KendaraanListrik::getKapasitasBaterai(); }
    string jenis() const override { return "Mobil"; }
};

class MotorListrik : public KendaraanListrik {
public:
    MotorListrik(string p, double soc) : KendaraanListrik(p, 3, soc) {}
    void terimaArus(double kwh) override { tambahEnergi(getSOC() < 90 ? kwh : kwh * 0.7); }
    double getSOC() const override { return KendaraanListrik::getSOC(); }
    double getKapasitasBaterai() const override { return KendaraanListrik::getKapasitasBaterai(); }
    string jenis() const override { return "Motor"; }
};

class BusListrik : public KendaraanListrik {
public:
    BusListrik(string p, double soc) : KendaraanListrik(p, 300, soc) {}
    void terimaArus(double kwh) override { tambahEnergi(getSOC() < 70 ? kwh : kwh * 0.6); }
    double getSOC() const override { return KendaraanListrik::getSOC(); }
    double getKapasitasBaterai() const override { return KendaraanListrik::getKapasitasBaterai(); }
    string jenis() const override { return "Bus"; }
};

// ================= DISPENSER =================
class DispenserPengisi {            // abstrak
private:
    KendaraanListrik* kendaraan = nullptr; // agregasi: tidak di-delete di sini
public:
    virtual ~DispenserPengisi() { cout << "[Destruktor] Dispenser\n"; }
    virtual string nama() const = 0;
    virtual double dayaKW() const = 0;
    virtual double tegangan() const = 0;
    double arus() const { return dayaKW() * 1000.0 / tegangan(); }

    void pasang(KendaraanListrik* k) { kendaraan = k; }
    void lepas() { kendaraan = nullptr; }
    KendaraanListrik* getKendaraan() const { return kendaraan; }
};

class FastChargingDC : public DispenserPengisi {
public:
    string nama() const override { return "Fast Charging DC"; }
    double dayaKW() const override { return 50; }
    double tegangan() const override { return 400; }
};

class StandardChargingAC : public DispenserPengisi {
public:
    string nama() const override { return "Standard Charging AC"; }
    double dayaKW() const override { return 7; }
    double tegangan() const override { return 220; }
};

// ================= KOMPONEN GARDU =================
class TransformatorDaya {
private:
    double kapasitasKW;
public:
    TransformatorDaya(double kw) : kapasitasKW(kw) { cout << "[Konstruktor] Transformator\n"; }
    ~TransformatorDaya() { cout << "[Destruktor] Transformator\n"; }
    bool cukup(double kw) const { return kw <= kapasitasKW; }
};

class ProteksiArusLebih {
private:
    double batasAmpere;
public:
    ProteksiArusLebih(double a) : batasAmpere(a) { cout << "[Konstruktor] Proteksi\n"; }
    ~ProteksiArusLebih() { cout << "[Destruktor] Proteksi\n"; }
    bool aman(double ampere) const { return ampere <= batasAmpere; }
};

// ================= TRANSAKSI =================
class GerbangPembayaran {
public:
    ~GerbangPembayaran() { cout << "[Destruktor] Gerbang pembayaran\n"; }
    bool verifikasi(double saldo, double tagihan) const { return saldo >= tagihan; }
};

class SesiPengisian {
private:
    double kwh = 0;
    int menit = 0;
public:
    void catat(double energi, int durasi) { kwh += energi; menit += durasi; }
    double tagihan() const { return kwh * TARIF_PER_KWH; }
    bool adaTagihan() const { return kwh > 0; }

    // asosiasi: sesi hanya MEMAKAI gerbang pembayaran
    bool bayar(const GerbangPembayaran& gerbang, double saldo, const KendaraanListrik& k) {
        if (!gerbang.verifikasi(saldo, tagihan())) return false;
        cout << "\n========== STRUK SPKLU ==========\n"
             << "Kendaraan : " << k.jenis() << " " << k.getPlat() << "\n"
             << "Energi    : " << kwh << " kWh\n"
             << "Durasi    : " << menit << " menit\n"
             << "SOC akhir : " << k.getSOC() << " %\n"
             << "Tagihan   : Rp " << tagihan() << "\n"
             << "Saldo     : Rp " << saldo << "\n"
             << "Sisa      : Rp " << saldo - tagihan() << "\n"
             << "=================================\n";
        kwh = 0;
        menit = 0;
        return true;
    }
};

// ================= STASIUN =================
class StasiunSPKLU {
private:
    TransformatorDaya trafo{150};        // komposisi
    ProteksiArusLebih proteksi{200};     // komposisi
    vector<DispenserPengisi*> dispenser; // agregasi
    vector<SesiPengisian> sesi;          // satu sesi per dispenser
public:
    ~StasiunSPKLU() { cout << "[Destruktor] Stasiun\n"; }
    void tambahDispenser(DispenserPengisi* d) { dispenser.push_back(d); sesi.emplace_back(); }
    int jumlah() const { return dispenser.size(); }
    DispenserPengisi* getDispenser(int i) const { return dispenser[i]; }
    SesiPengisian& getSesi(int i) { return sesi[i]; }

    void tampil() const {
        cout << "\n--- Daftar Dispenser ---\n";
        for (int i = 0; i < jumlah(); i++) {
            KendaraanListrik* k = dispenser[i]->getKendaraan();
            cout << i + 1 << ". " << dispenser[i]->nama() << " (" << dispenser[i]->dayaKW() << " kW) : ";
            if (k) cout << k->jenis() << " " << k->getPlat() << ", SOC " << k->getSOC() << "%\n";
            else cout << "kosong\n";
        }
    }

    bool pasang(int i, KendaraanListrik* k) {
        if (dispenser[i]->getKendaraan()) return false;
        for (auto* d : dispenser)
            if (d->getKendaraan() == k) return false; // sudah di dispenser lain
        dispenser[i]->pasang(k);
        return true;
    }

    // mengisi SEMUA dispenser yang terisi (polimorfisme)
    void isiSemua(int durasi) {
        double totalDaya = 0;
        for (int i = 0; i < jumlah(); i++) {
            DispenserPengisi* d = dispenser[i];
            KendaraanListrik* k = d->getKendaraan();
            if (!k) continue;
            if (!proteksi.aman(d->arus())) { cout << d->nama() << ": arus berlebih, diputus!\n"; continue; }
            if (!trafo.cukup(totalDaya + d->dayaKW())) { cout << d->nama() << ": daya trafo tidak cukup\n"; continue; }
            totalDaya += d->dayaKW();

            double socAwal = k->getSOC();
            int menit = 0;
            while (menit < durasi && k->getSOC() < 100) { // berhenti saat penuh
                k->terimaArus(d->dayaKW() / 60.0);        // dynamic binding
                menit++;
            }
            double energi = (k->getSOC() - socAwal) / 100.0 * k->getKapasitasBaterai();
            sesi[i].catat(energi, menit);
            cout << k->jenis() << " " << k->getPlat() << ": SOC " << socAwal << "% -> " << k->getSOC()
                 << "%, " << energi << " kWh, " << menit << " menit\n";
        }
        if (totalDaya == 0) cout << "Tidak ada kendaraan yang diisi.\n";
    }

    void ujiProteksi(double ampere) const {
        cout << "Arus " << ampere << " A -> " << (proteksi.aman(ampere) ? "AMAN" : "DIPUTUS") << "\n";
    }
};

// ================= INPUT =================
string bacaTeks(const string& pesan) {
    string s;
    do {
        cout << pesan;
        if (!getline(cin, s)) exit(0);
    } while (s.empty());
    return s;
}

double bacaAngka(const string& pesan, double mn, double mx) {
    while (true) {
        string s = bacaTeks(pesan);
        char* akhir = nullptr;
        double x = strtod(s.c_str(), &akhir);
        if (*akhir == '\0' && x >= mn && x <= mx) return x;
        cout << "Input tidak valid (" << mn << " - " << mx << ")\n";
    }
}

int bacaBulat(const string& pesan, int mn, int mx) {
    while (true) {
        double x = bacaAngka(pesan, mn, mx);
        if (x == static_cast<int>(x)) return static_cast<int>(x);
        cout << "Masukkan bilangan bulat.\n";
    }
}

// ================= DEMO SKENARIO UJI =================
void demo() {
    cout << "\n===== DEMO SKENARIO UJI =====\n";
    MobilListrik mobil("DEMO-MOBIL", 20);
    MotorListrik motor("DEMO-MOTOR", 50);
    BusListrik bus("DEMO-BUS", 30);
    FastChargingDC dc1, dc2;
    StandardChargingAC ac;
    GerbangPembayaran gerbang;
    {
        StasiunSPKLU s;
        s.tambahDispenser(&dc1);
        s.tambahDispenser(&ac);
        s.tambahDispenser(&dc2);

        cout << "\n[1] Kendaraan terparkir di slot dispenser";
        s.pasang(0, &mobil);
        s.pasang(1, &motor);
        s.pasang(2, &bus);
        s.tampil();

        cout << "\n[2] Pengisian polimorfik 30 menit\n";
        s.isiSemua(30);

        cout << "\n[3] Proteksi: pengisian berlebih dan arus lebih\n";
        s.isiSemua(600);
        s.ujiProteksi(125);
        s.ujiProteksi(250);

        cout << "\n[4] Tagihan mobil = kWh x Rp " << TARIF_PER_KWH << " = Rp " << s.getSesi(0).tagihan() << "\n";

        cout << "\n[5] Cetak struk";
        if (!s.getSesi(0).bayar(gerbang, 500000, mobil)) cout << "\nSaldo tidak cukup\n";
        cout << "\n[Stasiun keluar scope]\n";
    }
    cout << "Agregasi: " << mobil.getPlat() << " masih ada, SOC " << mobil.getSOC() << "%\n";
    cout << "===== DEMO SELESAI =====\n";
}

// ================= MAIN =================
int main() {
    cout << fixed << setprecision(2);

    FastChargingDC dc;
    StandardChargingAC ac1, ac2;
    GerbangPembayaran gerbang;
    vector<KendaraanListrik*> daftar; // koleksi heterogen, dimiliki main
    StasiunSPKLU stasiun;
    stasiun.tambahDispenser(&dc);
    stasiun.tambahDispenser(&ac1);
    stasiun.tambahDispenser(&ac2);

    int menu;
    do {
        cout << "\n===== MENU SPKLU =====\n"
             << "1. Tambah kendaraan\n2. Pasang kendaraan ke dispenser\n3. Mulai pengisian\n"
             << "4. Bayar dan cetak struk\n5. Keluar\n6. Demo skenario uji\n";
        menu = bacaBulat("Pilih: ", 1, 6);

        if (menu == 1) {
            int j = bacaBulat("Jenis (1=Mobil, 2=Motor, 3=Bus): ", 1, 3);
            string plat = bacaTeks("Plat nomor: ");
            double soc = bacaAngka("SOC awal (0-100): ", 0, 100);
            if (j == 1) daftar.push_back(new MobilListrik(plat, soc));
            else if (j == 2) daftar.push_back(new MotorListrik(plat, soc));
            else daftar.push_back(new BusListrik(plat, soc));
            cout << "Kendaraan ditambahkan.\n";
        } else if (menu == 2) {
            if (daftar.empty()) { cout << "Belum ada kendaraan.\n"; continue; }
            for (size_t i = 0; i < daftar.size(); i++)
                cout << i + 1 << ". " << daftar[i]->jenis() << " " << daftar[i]->getPlat() << "\n";
            int k = bacaBulat("Pilih kendaraan: ", 1, daftar.size());
            stasiun.tampil();
            int d = bacaBulat("Pilih dispenser: ", 1, stasiun.jumlah());
            cout << (stasiun.pasang(d - 1, daftar[k - 1]) ? "Berhasil dipasang.\n"
                     : "Gagal: dispenser terisi atau kendaraan sudah terpasang.\n");
        } else if (menu == 3) {
            stasiun.tampil();
            stasiun.isiSemua(bacaBulat("Durasi pengisian (menit, 1-600): ", 1, 600));
        } else if (menu == 4) {
            stasiun.tampil();
            int d = bacaBulat("Pilih dispenser: ", 1, stasiun.jumlah()) - 1;
            SesiPengisian& sesi = stasiun.getSesi(d);
            if (!sesi.adaTagihan()) { cout << "Tidak ada tagihan.\n"; continue; }
            cout << "Tagihan: Rp " << sesi.tagihan() << "\n";
            double saldo = bacaAngka("Saldo virtual (Rp): ", 0, 100000000);
            if (sesi.bayar(gerbang, saldo, *stasiun.getDispenser(d)->getKendaraan()))
                stasiun.getDispenser(d)->lepas();
            else cout << "Pembayaran ditolak: saldo tidak cukup.\n";
        } else if (menu == 6) {
            demo();
        }
    } while (menu != 5);

    for (auto* k : daftar) delete k; // mencegah memory leak
    return 0;
}
