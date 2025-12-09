// Content filter - May block some legitimate comments which match certain patterns
function filterContent(root = document) {
  root.querySelectorAll(".wpd-comment-text").forEach((comment) => {
    // Per-comment rules. Default settings are fairly strict, edit as necessary
    const rules = {
      maxParagraphs: 10,        // <p> nodes per comment
      maxParagraphLength: 1000, // Characters per paragraph
      maxTotalLength: 2500,     // Characters across all paragraphs
      maxBreaksPerParagraph: 5, // <br> nodes per paragraph
      maxTotalBreaks: 30,       // <br>'s across all paragraphs
    };

    let tracked = {
      paragraphs: 0,
      totalLength: 0,
      totalBreaks: 0,
      maxParagraphLength: 0,
      maxBreaksPerParagraph: 0,
    };

    const paragraphs = comment.querySelectorAll("p");
    tracked.paragraphs = paragraphs.length;
    paragraphs.forEach((p) => {
      const chars = (p.textContent || "").replace(/\s+/g, "").length;
      const breaks = p.querySelectorAll("br").length;
      if (chars > tracked.maxParagraphLength)
        tracked.maxParagraphLength = chars;
      if (breaks > tracked.maxBreaksPerParagraph)
        tracked.maxBreaksPerParagraph = breaks;
      tracked.totalLength += chars;
      tracked.totalBreaks += breaks;
    });

    // Enable/disable content rules here
    const filter = [
      rules.maxParagraphs < tracked.paragraphs,
      rules.maxParagraphLength < tracked.maxParagraphLength,
      rules.maxTotalLength < tracked.totalLength,
      rules.maxBreaksPerParagraph < tracked.maxBreaksPerParagraph,
      rules.maxTotalBreaks < tracked.totalBreaks,
    ];

    if (filter.some(Boolean)) {
      const commentContainer = comment.closest(".wpd-comment");
      if (commentContainer) {
        // commentContainer.style.display = "none";
        commentContainer.remove();
      }
    }
  });
}

// Setup filtering for dynamically loaded comments
const contentObserver = new MutationObserver((mutations) => {
  for (const mutation of mutations) {
    mutation.addedNodes.forEach((node) => {
      if (node.nodeType === 1) {
        if (node.matches(".wpd-comment-text")) {
          filterContent(node.parentNode || node);
        } else if (node.querySelectorAll) {
          const newComments = node.querySelectorAll(".wpd-comment-text");
          if (newComments.length) filterContent(node);
        }
      }
    });
  }
});

// Begin filtering
try {
  filterContent(document);
  contentObserver.observe(document.body, {
    childList: true,
    subtree: true,
  });
} catch (error) {
  console.warn("Content blocker error:", error);
}