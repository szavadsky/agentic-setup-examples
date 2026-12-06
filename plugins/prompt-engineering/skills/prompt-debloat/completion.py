# Portable stand-in for omp eval's `completion()`: same call shape, any OpenAI-compatible endpoint.
# Env: EXAM_BASE_URL, EXAM_API_KEY, EXAM_MODEL. `model` is accepted for omp compatibility; EXAM_MODEL picks the target.
import os
from concurrent.futures import ThreadPoolExecutor

from openai import OpenAI

client = OpenAI(base_url=os.environ["EXAM_BASE_URL"], api_key=os.environ["EXAM_API_KEY"])
pool = ThreadPoolExecutor(max_workers=16)


def completion(prompt, model=None, system=None):
    messages = ([{"role": "system", "content": system}] if system else []) + [{"role": "user", "content": prompt}]
    call = lambda: client.chat.completions.create(model=os.environ["EXAM_MODEL"], messages=messages).choices[0].message.content
    future = pool.submit(call)
    future.wait = future.result  # omp handles are awaited with .wait()
    return future
