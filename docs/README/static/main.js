const search = document.getElementById("search");
const category = document.getElementById("category");
const cards = Array.from(document.querySelectorAll("#cards .card"));
const count = document.getElementById("count");

function filterCards() {
    const query = search.value.trim().toLocaleLowerCase();
    const selectedCategory = category.value;
    let visible = 0;

    for (const card of cards) {
        const matchesQuery = card.textContent.toLocaleLowerCase().includes(query);
        const matchesCategory = !selectedCategory || card.dataset.category === selectedCategory;
        const show = matchesQuery && matchesCategory;
        card.hidden = !show;
        if (show) {
            visible += 1;
        }
    }

    count.textContent = `${visible} / ${cards.length} 件を表示`;
}

search.addEventListener("input", filterCards);
category.addEventListener("change", filterCards);
filterCards();