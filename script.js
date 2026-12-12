const movie = document.querySelector('#movie')
const play = document.querySelector('#play')
const chapters = [...document.querySelectorAll('[data-start]')]
const notice = document.querySelector('#notice')
const reduced = window.matchMedia('(prefers-reduced-motion: reduce)')
function revealControls() {
  play.hidden = true
  movie.controls = true
}
function highlight() {
  let index = 0
  for (let i = 1; i < chapters.length; i++) {
    if (movie.currentTime >= Number(chapters[i].dataset.start)) index = i
  }
  chapters.forEach((link, i) => {
    if (index === i) link.setAttribute('aria-current', 'true')
    else link.removeAttribute('aria-current')
  })
}
async function watch(start) {
  notice.textContent = ''
  revealControls()
  if (typeof start === 'number') movie.currentTime = start
  try {
    await movie.play()
  } catch (error) {
    if (error.name !== 'AbortError') {
      notice.textContent = 'Use the player controls to start the trailer or download the MP4.'
    }
  }
}
movie.controls = false
play.hidden = false
play.addEventListener('click', () => { watch(0); movie.focus({preventScroll:true}) })
chapters.forEach(link => link.addEventListener('click', e => {
  if (e.ctrlKey || e.metaKey || e.altKey || e.shiftKey) return
  e.preventDefault()
  watch(Number(link.dataset.start))
  if (movie.getBoundingClientRect().top < 0) {
    movie.scrollIntoView({behavior: reduced.matches ? 'instant' : 'smooth', block: 'center'})
  }
}))
movie.addEventListener('play', revealControls)
movie.addEventListener('timeupdate', highlight)
movie.addEventListener('seeked', highlight)
movie.addEventListener('error', revealControls)
movie.addEventListener('ended', () => {
  play.hidden = false
  movie.controls = false
  play.setAttribute('aria-label', 'Replay trailer')
})
