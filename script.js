
const sqlInput = document.getElementById("sqlInput");
const executeBtn = document.getElementById("executeBtn");
const clearBtn = document.getElementById("clearBtn");
const output = document.getElementById("output");
const status = document.getElementById("status");

const API_URL = "/api/sql";

executeBtn.addEventListener("click", executeQuery);

clearBtn.addEventListener("click", function () {
    sqlInput.value = "";
    output.textContent = "Your query output will appear here...";
});

sqlInput.addEventListener("keydown", function (event) {
    if (event.ctrlKey && event.key === "Enter") {
        executeQuery();
    }
});

async function executeQuery() {
    const sql = sqlInput.value.trim();

    if (!sql) {
        output.textContent = "Please enter an SQL query.";
        return;
    }

    executeBtn.disabled = true;
    status.textContent = "Executing...";

    try {
        const response = await fetch(API_URL, {
            method: "POST",
            headers: {
                "Content-Type": "text/plain"
            },
            body: sql
        });

        const result = await response.text();

        output.textContent = result;

        status.textContent = response.ok
            ? "Backend connected"
            : "Request failed";

    } catch (error) {
        output.textContent =
            "Cannot connect to DBShield C++ backend.\n" +
            "Please start the backend server first.";

        status.textContent = "Backend not connected";

    } finally {
        executeBtn.disabled = false;
    }
}
