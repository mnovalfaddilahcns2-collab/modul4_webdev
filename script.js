// --- BAGIAN 1: Load Anime Ongoing (Jalan Otomatis saat web dibuka) ---
async function loadOngoingAnime() {
    const listContainer = document.getElementById('anime-list');
    
    // Endpoint Jikan untuk Season Sekarang
    const url = 'https://api.jikan.moe/v4/seasons/now'; // Ganti dengan endpoint yang benar

    try {
        const response = await fetch(url); // Lengkapi bagian ini
        const result = await response.json();
        
        // Kita ambil 12 anime teratas saja biar tidak terlalu berat
        const animeList = result.data.slice(0, 12); 

        // Kosongkan container (hapus tulisan loading)
        listContainer.innerHTML = '';

        // Loop setiap anime dan buat kartunya
        animeList.forEach(anime => {
            const card = document.createElement('div');
            card.className = 'anime-card';
            
            // Cek rating, kalau null tulis 'N/A'
            const score = anime.score ? `⭐ ${anime.score}` : '⭐ N/A';

            card.innerHTML = `
                <img src="${anime.images.jpg.image_url}" alt="${anime.title}">
                <div class="anime-info">
                    <h3>${anime.title}</h3>
                    <div class="rating">${score}</div>
                </div>
            `;
            listContainer.appendChild(card);
        });

    } catch (error) {
        console.error(error);
        listContainer.innerHTML = '<p>Gagal memuat data anime :(</p>';
    }
}

// --- BAGIAN 2: Gacha Character (Jalan saat tombol ditekan) ---
async function gachaCharacter() {
    const gachaResult = document.getElementById('gacha-result');
    gachaResult.innerHTML = '<p class="loading">Summoning...</p>';

    // Endpoint Jikan untuk Karakter Random
    const url = 'https://api.jikan.moe/v4/random/characters'; // Ganti dengan endpoint yang benar

    try {
        const response = await fetch(url); // Lengkapi bagian ini
        const result = await response.json();
        const char = result.data;

        // Tampilkan hasil
        gachaResult.innerHTML = `
            <img src="${char.images.jpg.image_url}" alt="${char.name}">
            <h3>${char.name}</h3>
            <p style="font-size: 0.8em; color: #aaa;">${char.name_kanji || ''}</p>
            <a href="${char.url}" target="_blank" style="color: #ffcb05; font-size: 0.8em;">Lihat Profil</a>
        `;

    } catch (error) {
        console.error(error);
        gachaResult.innerHTML = '<p>Gacha gagal, coba lagi!</p>';
    }
}

// Jalankan fungsi load anime saat halaman pertama kali dibuka
loadOngoingAnime();