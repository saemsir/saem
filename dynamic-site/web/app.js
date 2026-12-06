"use strict";

const form = document.getElementById("calculation-form");
const kernelStatus = document.getElementById("kernel-status");
const result = document.getElementById("result");
const calculationStatus = document.getElementById("calculation-status");
const submitButton = form.querySelector("button[type='submit']");

async function checkKernel() {
  try {
    const response = await fetch("/api/v1/health", { headers: { Accept: "application/json" } });
    const payload = await response.json();
    if (!response.ok || payload.status !== "ok" || payload.apiVersion !== 1) {
      throw new Error("The local kernel API did not report a ready v1 service.");
    }
    kernelStatus.textContent = "C17 kernel connected";
    kernelStatus.dataset.state = "ready";
  } catch (error) {
    kernelStatus.textContent = "Kernel connection unavailable";
    kernelStatus.dataset.state = "error";
    calculationStatus.textContent = error.message;
    submitButton.disabled = true;
  }
}

form.addEventListener("submit", async (event) => {
  event.preventDefault();
  result.textContent = "…";
  calculationStatus.textContent = "Checking the exact expression…";
  submitButton.disabled = true;
  try {
    const response = await fetch("/api/v1/kernel/rational", {
      method: "POST",
      headers: { "Content-Type": "application/json", Accept: "application/json" },
      body: JSON.stringify({
        operation: document.getElementById("operation").value,
        left: document.getElementById("left").value.trim(),
        right: document.getElementById("right").value.trim()
      })
    });
    const payload = await response.json();
    if (!response.ok) {
      throw new Error(payload.message || `Kernel request failed (${response.status}).`);
    }
    result.textContent = payload.result;
    calculationStatus.textContent = "Returned by the C17 exact-rational kernel.";
  } catch (error) {
    result.textContent = "No exact result";
    calculationStatus.textContent = error.message;
  } finally {
    submitButton.disabled = false;
  }
});

checkKernel();

const atswForm = document.getElementById("atsw-form");
const atswStatus = document.getElementById("atsw-status");
const atswResult = document.getElementById("atsw-result");
const atswResultStatus = document.getElementById("atsw-result-status");
const atswPoints = document.getElementById("atsw-points");
const atswAddPoint = document.getElementById("atsw-add-point");

function refreshAtswPoints() {
  const rows = [...atswPoints.querySelectorAll(".atsw-point")];
  atswAddPoint.disabled = rows.length >= 32;
  rows.forEach((row, index) => {
    row.querySelector("legend").textContent = `Point ${index + 1}`;
    const removeButton = row.querySelector("button");
    if (removeButton) removeButton.hidden = rows.length === 1;
  });
}

atswAddPoint.addEventListener("click", () => {
  if (atswPoints.children.length >= 32) return;
  const row = document.createElement("fieldset");
  row.className = "atsw-point";
  const legend = document.createElement("legend");
  row.append(legend);
  for (const [field, labelText] of [
    ["mass", "Mass"],
    ["velocity", "Velocity"],
    ["ds", "Displacement ds"]
  ]) {
    const label = document.createElement("label");
    label.append(document.createTextNode(labelText));
    const input = document.createElement("input");
    input.dataset.field = field;
    input.type = "text";
    input.inputMode = "decimal";
    input.maxLength = 64;
    input.required = true;
    input.value = field === "ds" ? "0" : "1";
    label.append(input);
    row.append(label);
  }
  const removeButton = document.createElement("button");
  removeButton.className = "secondary-button";
  removeButton.type = "button";
  removeButton.textContent = "Remove point";
  removeButton.addEventListener("click", () => {
    row.remove();
    refreshAtswPoints();
  });
  row.append(removeButton);
  atswPoints.append(row);
  refreshAtswPoints();
});

refreshAtswPoints();

atswForm.addEventListener("submit", async (event) => {
  event.preventDefault();
  atswResult.textContent = "…";
  atswResultStatus.textContent = "Checking the exact path cost…";
  atswStatus.dataset.state = "";
  try {
    const response = await fetch("/api/v1/atsw/action", {
      method: "POST",
      headers: { "Content-Type": "application/json", Accept: "application/json" },
      body: JSON.stringify({
        points: [...atswPoints.querySelectorAll(".atsw-point")].map((row) => ({
          mass: row.querySelector('[data-field="mass"]').value.trim(),
          velocity: row.querySelector('[data-field="velocity"]').value.trim(),
          ds: row.querySelector('[data-field="ds"]').value.trim()
        }))
      })
    });
    const payload = await response.json();
    if (!response.ok) throw new Error(payload.message || `ATSW request failed (${response.status}).`);
    atswResult.textContent = payload.action;
    atswResultStatus.textContent = "Returned exactly by the C17 cos_rat bridge.";
    atswStatus.textContent = "Exact rational action: verified";
    atswStatus.dataset.state = "ready";
  } catch (error) {
    atswResult.textContent = "No exact result";
    atswResultStatus.textContent = error.message;
    atswStatus.textContent = "Exact rational action: refused";
    atswStatus.dataset.state = "error";
  }
});

const algebraForm = document.getElementById("algebra-form");
const algebraResult = document.getElementById("algebra-result");
const algebraResultStatus = document.getElementById("algebra-result-status");

algebraForm.addEventListener("submit", async (event) => {
  event.preventDefault();
  algebraResult.textContent = "…";
  algebraResultStatus.textContent = "Checking the exact algebra element…";
  const componentText = document.getElementById("algebra-components").value;
  const components = componentText.split(",").map((value) => value.trim());
  if (components.some((value) => value.length === 0)) {
    algebraResult.textContent = "No exact result";
    algebraResultStatus.textContent = "Enter comma-separated decimal components without empty entries.";
    return;
  }
  try {
    const response = await fetch("/api/v1/algebra/norm", {
      method: "POST",
      headers: { "Content-Type": "application/json", Accept: "application/json" },
      body: JSON.stringify({
        level: Number(document.getElementById("algebra-level").value),
        components
      })
    });
    const payload = await response.json();
    if (!response.ok) throw new Error(payload.message || `Algebra request failed (${response.status}).`);
    algebraResult.textContent = payload.normSquared;
    algebraResultStatus.textContent = `Exact norm squared in ${payload.algebra}, returned by C17.`;
  } catch (error) {
    algebraResult.textContent = "No exact result";
    algebraResultStatus.textContent = error.message;
  }
});
