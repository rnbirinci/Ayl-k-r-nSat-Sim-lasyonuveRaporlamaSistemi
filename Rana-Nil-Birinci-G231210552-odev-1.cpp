/****************************************************************************
**					        SAKARYA ÜNİVERSİTESİ
**			       BİLGİSAYAR VE BİLİŞİM BİLİMLERİ FAKÜLTESİ
**				        BİLGİSAYAR MÜHENDİSLİĞİ BÖLÜMÜ
**				          PROGRAMLAMAYA GİRİŞİ DERSİ
**
**				ÖDEV NUMARASI....: 1
**				ÖĞRENCİ ADI......: Rana Nil Birinci
**				ÖĞRENCİ NUMARASI.: g231210552
**				DERS GRUBU.......: 2. Öğretim B grubu
****************************************************************************/
#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <cfloat>

using namespace std;

// Sabit sayılar
const int URUN_SAYISI = 20; // Firma 20 tane urun satiyor

const int AY_ADEDI = 12;
const int AYDAKI_GUN_ADEDI = 30;

const int PARCA_SAYISI = 4;                         // Firma urun stringindeki parca sayisi
const int TOTAL_PARCA = URUN_SAYISI * PARCA_SAYISI; // firma urun stringindeki toplam parca sayisi

// Rastgele float üretimi [min, max]
float rastgeleFloat(float min, float max)
{
    int randInt = rand();
    
    // rastgele int sayiyi 0.0 ila 1.0 arasindaki bir float'a donustur
    float randFloat = (float)randInt / (float)RAND_MAX;

    // buldugumzu 0.0 ila 1.0 arasinda bulunan random float ile max-min farkini carpiyoruz
    // sonra belirttigimiz araliga gelmesi icin min ile topluyoruz.
    return min + randFloat * (max - min);
}

// Rastgele int üretimi [min, max]
int rastgeleInt(int min, int max)
{
    if (max < min) // min max'tan buyuk olmamali. Max'i donelim
        return max;

    return min + rand() % (max - min + 1);
}

struct Urun
{
    string adi;
    int stokMiktari;
    double alisFiyati;
    double satisFiyati;
    double kdvOrani;
    double toplamKar;
    int toplamSatis;
    int aylikSatis;
};

struct FirmaGiderleri
{
    float kira;
    float personel;
    float elektrik;
    float su;

    // Firma Giderini toplayan ve degistirilemez sonuc veren fonksiyon
    float toplam() const
    {
        return kira + personel + elektrik + su;
    }
};

struct AylikRapor
{
    int ay;
    double toplamGelir;
    double toplamHarcama;
    double kar;
    Urun enCokSatilanUrun;
    Urun enAzSatilanUrun;
    Urun enCokKarEttirenUrun;
    Urun enAzKarEttirenUrun;
};

// Firma urun stringindeki parca sayisi kadar elemani olacak bir parcalar
struct FirmaUrunString
{
    string parcalar[TOTAL_PARCA];
};

struct Firma
{
    Urun urunler[URUN_SAYISI];
    FirmaGiderleri giderler;
    AylikRapor aylikRaporlar[AY_ADEDI];
    float yillikKar;

    // Firma'ya urunleri ekleyen struct fonksiyonu
    void urunEkle(FirmaUrunString firmaUrunString)
    {
        // her bir urun icin gerekli parametreler sting parcalarindan aliniyor
        for (int j = 0; j < URUN_SAYISI; j++)
        {
            int index = j * 4; // Her ürün için 4 parça var: adi, stok, alisFiyati, kdvOrani
            urunler[j].adi = firmaUrunString.parcalar[index];
            urunler[j].stokMiktari = stoi(firmaUrunString.parcalar[index + 1]);
            urunler[j].alisFiyati = stof(firmaUrunString.parcalar[index + 2]);
            urunler[j].kdvOrani = stof(firmaUrunString.parcalar[index + 3]);

            // Satış fiyatını hesapla: alış fiyatı + alis fiyatinin min%30-max%50 rastgelesi
            urunler[j].satisFiyati = urunler[j].alisFiyati + rastgeleFloat(urunler[j].alisFiyati * 0.3f, urunler[j].alisFiyati * 0.5f);

            // Başlangıçta kar ve toplam satışları sıfırla
            urunler[j].toplamKar = 0.0f;
            urunler[j].toplamSatis = 0;
        }
    }
};

// Firmaurun stringini oluşturan fonksiyon
string firmaUrunStringiniOlustur()
{
    string urunler[URUN_SAYISI] = {
        "mouse", "mikrofon", "cep telefonu", "masaüstü bilgisayar", "laptop", "USB",
        "klavye", "kahve makinesi", "air fryer", "mikrodalga", "firin", "televizyon",
        "hoparlor", "ampul", "camasir makinesi", "oyun konsolu", "hesap makinesi",
        "bulasik makinesi", "kulaklik", "buzdolabi"};

    int stok[URUN_SAYISI] = {20, 15, 18, 12, 25, 30, 40, 10, 47, 8, 7, 22, 16, 50, 9, 14, 11, 6, 47, 13};
    float alisFiyati[URUN_SAYISI] = {51.00, 89.50, 66.40, 45.09, 96.50, 25.00, 70.00, 32.40, 150.00, 32.40, 500.00, 220.00, 15.00, 300.00, 120.00, 60.00, 10.00, 45.10, 22.50, 27.50};
    float kdvOrani[URUN_SAYISI] = {0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20};

    string s = "";
    // her bir urun icin string'e aralarinda ve sonunda virgul olacak sekilde gerekli parametreleri ekleyen dongu
    for (int i = 0; i < URUN_SAYISI; i++)
    {
        if (i != 0)
            s += ",";

        s += urunler[i] + "," + to_string(stok[i]) + "," + to_string(alisFiyati[i]) + "," + to_string(kdvOrani[i]);
    }

    return s;
}

// verilen firmaUrun stringini ayiricilar araciligiyla parcalar'a ayiracak fonksiyon
FirmaUrunString stringiParcala(string firmaUrun, char ayirici)
{
    FirmaUrunString parcalarStruct;
    int firmaUrunUzunluk = firmaUrun.length();

    int parcaNo = 0;
    int parcaBaslangicPozisyonu = 0;
    for (int pozisyon = 0; pozisyon <= firmaUrunUzunluk; pozisyon++)
    {
        // pozisyonun ayirici ya da stringin sonu olup olmadigini kontrol et, eger herhangi bir tanesi 1 ise if'e girer
        // parcalarStructin parcaNo'uncu parcasini parcaBaslangicPozisyonu'ndan sonraki karakterden pozisyon - parcaBaslangicPozisyonu
        // kadar sonrasina esitle. simdiki pozisyonu sonAyiriciPozisyona koy, parcaNoy'u arttir.
        if (pozisyon == firmaUrunUzunluk || firmaUrun[pozisyon] == ayirici)
        {
            parcalarStruct.parcalar[parcaNo] = firmaUrun.substr(parcaBaslangicPozisyonu, pozisyon - parcaBaslangicPozisyonu);

            parcaBaslangicPozisyonu = pozisyon + 1;
            parcaNo++;
        }
    }

    return parcalarStruct;
}

// Firma giderlerini kullanicidan alan ve firma'ya ekleyen fonksiyon
Firma firmaGiderleriniAl(Firma firma) // bu fonksiyon Firma tipi tutan bir address alsin
{
    cout << "Firma giderlerini giriniz: " << endl;
    cout << "Kira: ";
    cin >> firma.giderler.kira;
    cout << "Personel: ";
    cin >> firma.giderler.personel;
    cout << "Elektrik: ";
    cin >> firma.giderler.elektrik;
    cout << "Su: ";
    cin >> firma.giderler.su;
    
    return firma;
}

// Yillik simulasyon fonksiyonu
Firma yillikSimulasyon(Firma firma, int artisPeriyodu, float artisOrani)
{
    // Her ay icin bir dongu donecegim. her dongude bos bir aylik rapor hazirlayip ic dongude kullanacagim.
    for (int ay = 1; ay <= AY_ADEDI; ay++)
    {
        AylikRapor aylikRapor;

        aylikRapor.ay = ay;
        aylikRapor.toplamGelir = 0.0f;
        aylikRapor.toplamHarcama = 0.0f;
        aylikRapor.kar = 0.0f;
        aylikRapor.enCokSatilanUrun = firma.urunler[0];
        aylikRapor.enAzSatilanUrun = firma.urunler[0];
        aylikRapor.enCokKarEttirenUrun = firma.urunler[0];
        aylikRapor.enAzKarEttirenUrun = firma.urunler[0];

        // her bir urun icin bir dongu doneegim. Bu dongude ilgili urunu firmadan alip bir ic dongude kullanacagim
        for (int j = 0; j < URUN_SAYISI; j++)
        {
            Urun urun = firma.urunler[j];
            int aylikSatis = 0;

            // suan bir aydayim. Bu ayin her bir gunu icin urunun gunluk satisini, stok miktarinin min %60 max %80 olacak sekilde belirliyorum
            // belirledigim rakami stoktan cikariyorum, aylik satisa ekliyorum. Kar, gelir hesaplarini yapiyorum
            for (int gun = 0; gun < AYDAKI_GUN_ADEDI; gun++)
            {
                if (urun.stokMiktari <= 0)
                    break;

                int minSatis = urun.stokMiktari * 6 / 10;
                int maxSatis = urun.stokMiktari * 8 / 10;

                // Max satis miktarı, min satis miktarından küçük olamaz, eğer öyleyse eşitlerim
                if (maxSatis < minSatis)
                    maxSatis = minSatis;

                int urununGunlukSatisMiktari = rastgeleInt(minSatis, maxSatis);

                // Günlük satış miktarı, stok miktarından fazla olamaz/olmamalı
                if (urununGunlukSatisMiktari > urun.stokMiktari)
                    urununGunlukSatisMiktari = urun.stokMiktari;

                urun.stokMiktari -= urununGunlukSatisMiktari;
                aylikSatis += urununGunlukSatisMiktari;

                // Kar hesaplama: (satış fiyatı - alış fiyatı) * miktar
                float urununGunlukKari = (urun.satisFiyati - urun.alisFiyati) * urununGunlukSatisMiktari;
                urun.toplamKar += urununGunlukKari;
                urun.toplamSatis += urununGunlukSatisMiktari;

                // Günlük gelir ve harcama hesaplama
                float urunGelir = urununGunlukSatisMiktari * urun.satisFiyati;
                float urunHarcama = urununGunlukSatisMiktari * urun.alisFiyati;

                aylikRapor.toplamGelir += urunGelir;
                aylikRapor.toplamHarcama += urunHarcama;
                aylikRapor.kar += urununGunlukKari;
            }

            // 30 gunluk dongu bitti. toplam satisi aylik satista biriktirmistik. urunun aylik satisina ekliyorum.
            urun.aylikSatis += aylikSatis;

            // eger bu urun aylik rapordaki en cok satilan urunden fazla satildiysa yeni en cok satilan urun bu urun
            if (urun.toplamSatis > aylikRapor.enCokSatilanUrun.toplamSatis)
                aylikRapor.enCokSatilanUrun = urun;

            // eger bu urun aylik rapordaki en az satilan urunden az satildiysa yeni en az satilan urun bu urun
            if (urun.toplamSatis < aylikRapor.enAzSatilanUrun.toplamSatis)
                aylikRapor.enAzSatilanUrun = urun;

            // eger bu urun aylik rapordaki en kar ettiren urunden fazla kar ettiyse yeni en karli urun bu urun
            if (urun.toplamKar > aylikRapor.enCokKarEttirenUrun.toplamKar)
                aylikRapor.enCokKarEttirenUrun = urun;

            // eger bu urun aylik rapordaki en az kar ettiren urunden az kar ettiyse yeni en az karli urun bu urun
            if (urun.toplamKar < aylikRapor.enAzKarEttirenUrun.toplamKar)
                aylikRapor.enAzKarEttirenUrun = urun;

            firma.urunler[j] = urun;
        }

        aylikRapor.kar -= firma.giderler.toplam();

        firma.yillikKar += aylikRapor.kar;
        firma.aylikRaporlar[ay - 1] = aylikRapor;

        // kullanicinin girdigi artis periyodu zamani geldi ise urunun alis fiyatini kullanicinin girdigi artis orani
        // kadar arttirip satis fiyatini tekrar istenen sekilde hesapliyorum
        if (ay % artisPeriyodu == 0)
        {
            for (int j = 0; j < URUN_SAYISI; j++)
            {
                Urun urun = firma.urunler[j];
                urun.alisFiyati += urun.alisFiyati * artisOrani;
                urun.satisFiyati = urun.alisFiyati + rastgeleFloat(urun.alisFiyati * 0.3f, urun.alisFiyati * 0.5f);
                firma.urunler[j] = urun;
            }
        }

        // Her ay sonunda stok miktarlarini yeniden belirleme
        // Stok güncellemesi: 2 * kalan stok + satilan miktarin %70-%100 arasi
        for (int j = 0; j < URUN_SAYISI; j++)
        {
            Urun urun = firma.urunler[j];

            int minSatis = urun.aylikSatis * 7 / 10;
            int maxSatis = urun.aylikSatis;
            int ekStok = rastgeleInt(minSatis, maxSatis);
            urun.stokMiktari = (2 * urun.stokMiktari) + ekStok;

            urun.aylikSatis = 0;
            firma.urunler[j] = urun;
        }

        // Aylik raporu ekrana yazdirma
        cout << "Ay: " << aylikRapor.ay << endl;
        cout << "Toplam Gelir: " << (long)aylikRapor.toplamGelir << endl;
        cout << "Toplam Harcama: " << (long)aylikRapor.toplamHarcama << endl;
        cout << "Kar: " << aylikRapor.kar << endl;
        cout << "En Cok Satilan Urun: " << aylikRapor.enCokSatilanUrun.adi << endl;
        cout << "En Az Satilan Urun: " << aylikRapor.enAzSatilanUrun.adi << endl;
        cout << "En Cok Kar Ettiren Urun: " << aylikRapor.enCokKarEttirenUrun.adi << endl;
        cout << "En Az Kar Ettiren Urun: " << aylikRapor.enAzKarEttirenUrun.adi << endl;
        cout << endl;
    }

    return firma;
}

int main()
{
    srand(time(NULL)); // Rastgele sayi uretmek icin seed ve rastelelestirilen veriler her ay farkli ciksin diye

    string firmaurun = firmaUrunStringiniOlustur();

    FirmaUrunString parcalar = stringiParcala(firmaurun, ',');

    Firma firma;
    firma.urunEkle(parcalar);

    firma = firmaGiderleriniAl(firma);

    // Alış fiyatı artışını kullanıcıdan al
    int artisPeriyodu;
    float artisOrani;
    cout << "\nAlış Fiyatı Artış Periyodu (1: Ayda bir, 2: İki ayda bir, 3: Üç ayda bir, 4: Dört ayda bir): ";
    cin >> artisPeriyodu;
    cout << "Artış Oranı (%) : ";
    cin >> artisOrani;
    float artisOraniDecimali = artisOrani / 100.0f; // Yüzdeyi ondalık hale getir, yani %10'u 0.1 haline getiriyorum burada

    firma = yillikSimulasyon(firma, artisPeriyodu, artisOraniDecimali);

    // Yillik rapor
    cout << "Yillik Finansal Raporunuz: " << endl;
    cout << "Firma Giderleri: " << firma.giderler.toplam() * AY_ADEDI << endl;
    cout << "Net Kar: " << firma.yillikKar << endl;

    Urun enKarliUrun = firma.urunler[0];
    Urun enAzKarliUrun = firma.urunler[0];

    // En karlı ve en az karlı ürünleri bulma
    for (int i = 1; i < URUN_SAYISI; i++)
    {
        Urun urun = firma.urunler[i];

        if (urun.toplamKar > enKarliUrun.toplamKar)
            enKarliUrun = urun;

        if (urun.toplamKar < enAzKarliUrun.toplamKar)
            enAzKarliUrun = urun;

        firma.urunler[i] = urun;
    }

    cout << "En Karli Urun: " << enKarliUrun.adi << endl;
    cout << "En Az Karli Urun: " << enAzKarliUrun.adi << endl;

    Urun enCokSatilanUrun = firma.urunler[0];
    Urun enAzSatilanUrun = firma.urunler[0];

    // En cok ve en az satilan urunleri bulma
    for (int i = 1; i < URUN_SAYISI; i++)
    {
        Urun urun = firma.urunler[i];

        if (urun.toplamSatis > enCokSatilanUrun.toplamSatis)
            enCokSatilanUrun = urun;

        if (urun.toplamSatis < enAzSatilanUrun.toplamSatis)
            enAzSatilanUrun = urun;

        firma.urunler[i] = urun;
    }

    AylikRapor enKarliAy = firma.aylikRaporlar[0];
    AylikRapor enAzKarliAy = firma.aylikRaporlar[0];

    // En karlı ve en az karlı ayları bulma
    for (int i = 1; i < AY_ADEDI; i++)
    {
        AylikRapor aylikRapor = firma.aylikRaporlar[i];

        if (aylikRapor.kar > enKarliAy.kar)
            enKarliAy = aylikRapor;

        if (aylikRapor.kar < enAzKarliAy.kar)
            enAzKarliAy = aylikRapor;

        firma.aylikRaporlar[i] = aylikRapor;
    }

    cout << "En Karli Ay: " << enKarliAy.ay << endl;
    cout << "En Az Karli Ay: " << enAzKarliAy.ay << endl;

    return 0;
}