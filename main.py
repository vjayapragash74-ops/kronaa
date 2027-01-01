
import os
import secrets

from fastapi import FastAPI, Header, HTTPException
from pydantic import BaseModel, Field
from google import genai

API_KEY = os.getenv("GEMINI_API_KEY")
MODEL = os.getenv("GEMINI_MODEL", "gemini-2.5-flash")
ACCESS_TOKEN = os.getenv("KRONA_ACCESS_TOKEN")

app = FastAPI(
    title="KRONA V3 AI Server",
    version="3.0"
)

client = genai.Client(api_key=API_KEY) if API_KEY else None


class ChatRequest(BaseModel):
    message: str = Field(min_length=1, max_length=4000)


@app.get("/")
def home():
    return {
        "device": "KRONA V3",
        "status": "online"
    }


@app.get("/health")
def health():
    return {
        "status": "online",
        "device": "KRONA V3",
        "ai_configured": client is not None
    }


@app.post("/chat")
def chat(
    request: ChatRequest,
    x_krona_token: str = Header(default="")
):
    if not ACCESS_TOKEN:
        raise HTTPException(
            status_code=503,
            detail="Server security is not configured."
        )

    if not secrets.compare_digest(
        x_krona_token,
        ACCESS_TOKEN
    ):
        raise HTTPException(
            status_code=401,
            detail="Unauthorized."
        )

    if client is None:
        raise HTTPException(
            status_code=503,
            detail="Gemini is not configured."
        )

    try:
        response = client.models.generate_content(
            model=MODEL,
            contents=request.message.strip()
        )

        if not response.text:
            raise HTTPException(
                status_code=502,
                detail="Empty AI response."
            )

        return {
            "device": "KRONA V3",
            "reply": response.text
        }

    except HTTPException:
        raise

    except Exception:
        raise HTTPException(
            status_code=502,
            detail="Cloud AI request failed."
        )
